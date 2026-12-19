// 输入：审批编号、评论对象、当前员工和 DAO 查询结果。
// 输出：审批详情与评论、撤销的执行结果。
// 位置：审批服务，负责业务规则与事务。变更时同步更新本说明及所在目录的 README。
package com.zeroone.star.bizoffice.service.flow;

import com.zeroone.star.bizoffice.dao.flow.ApprovalDao;
import com.zeroone.star.bizoffice.dao.flow.ApprovalDao.EmployeeIdentity;
import com.zeroone.star.bizoffice.dao.flow.ApprovalDao.Instance;
import com.zeroone.star.project.dto.j4.bizoffice.flow.AddCommentDTO;
import com.zeroone.star.project.dto.j4.bizoffice.flow.AuditDTO;
import com.zeroone.star.project.vo.j4.bizoffice.flow.CommentVO;
import com.zeroone.star.project.vo.j4.bizoffice.flow.FlowInstanceDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.flow.FlowInstanceDetailVO.AuditRecord;
import java.util.ArrayList;
import java.util.List;
import lombok.RequiredArgsConstructor;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

@Service
@RequiredArgsConstructor
public class ApprovalActionService {
    private static final int PROCESSING = 2;
    private static final int CANCELED = 9;

    private final ApprovalActorResolver actors;
    private final ApprovalDao dao;

    @Transactional(readOnly = true)
    public FlowInstanceDetailVO getDetail(Long instanceId) {
        EmployeeIdentity actor = actors.currentActor();
        Instance approval = findApproval(instanceId, actor, false);
        checkParticipant(approval, actor);

        List<AuditRecord> timeline = new ArrayList<>();
        for (ApprovalDao.TimelineRow row : dao.listTimeline(approval)) {
            timeline.add(new AuditRecord(row.instanceTaskId(), row.taskName(), row.handlerNames(),
                    statusLabel(row.status()), row.remark(), row.finishTime(), List.of()));
        }
        if (approval.status() == CANCELED) {
            timeline.add(new AuditRecord(null, "撤销审批", approval.initiatorName(), "已撤销", null,
                    approval.finishTime(), List.of()));
        }
        List<CommentVO> comments = dao.listComments(approval).stream()
                .map(row -> new CommentVO(row.creatorName(), row.content(), row.createTime()))
                .toList();
        if (!comments.isEmpty()) {
            if (timeline.isEmpty()) {
                timeline.add(new AuditRecord(null, "评论", null, statusLabel(approval.status()), null, null, comments));
            } else {
                timeline.get(timeline.size() - 1).setCommentList(comments);
            }
        }
        return new FlowInstanceDetailVO(flowTypeLabel(approval.type()), approval.currentTaskId(),
                approval.businessCode(), timeline);
    }

    @Transactional
    public void addComment(AddCommentDTO comment) {
        EmployeeIdentity actor = actors.currentActor();
        Instance approval = findApproval(comment.getInstanceId(), actor, true);
        checkParticipant(approval, actor);
        Long instanceTaskId = dao.findInstanceTaskId(approval, comment.getCurrentTaskId())
                .orElseThrow(() -> new ResponseStatusException(HttpStatus.BAD_REQUEST, "该步骤不属于这次审批"));
        dao.insertComment(approval, instanceTaskId, actor.employeeId(), comment.getContent().strip());
    }

    @Transactional
    public void cancel(Long instanceId) {
        EmployeeIdentity actor = actors.currentActor();
        Instance approval = findApproval(instanceId, actor, true);
        if (approval.initiatorId() != actor.employeeId()) {
            throw new ResponseStatusException(HttpStatus.FORBIDDEN, "只有发起人可以撤销");
        }
        if (approval.status() == CANCELED) {
            return;
        }
        if (approval.status() != PROCESSING) {
            throw new ResponseStatusException(HttpStatus.CONFLICT, "只有审核中的审批可以撤销");
        }
        if (approval.businessId() > 0) {
            throw new ResponseStatusException(HttpStatus.CONFLICT, "该审批关联业务单据，撤销联动尚未接入");
        }
        if (dao.updateInstanceStatus(approval, PROCESSING, CANCELED) != 1) {
            throw new ResponseStatusException(HttpStatus.CONFLICT, "审批状态已变化，请刷新");
        }
        dao.updatePendingTasksStatus(approval, CANCELED);
    }

    /**
     * 审核审批（支持批量，整批原子）
     * <p>按流程实例任务ID批量审核：审批状态 3 通过、4 驳回；任一任务校验失败或更新失败则整批回滚，
     * 全部成功才提交。通过后若实例下已无待办任务，则实例置为通过；驳回则实例置为驳回。</p>
     *
     * @param dto 审核数据（实例任务ID列表、审核结果、审核备注）
     */
    @Transactional
    public void updateAudit(AuditDTO dto) {
        EmployeeIdentity actor = actors.currentActor();
        Integer auditStatus = dto.getAuditStatus();
        if (auditStatus == null || (auditStatus != 3 && auditStatus != 4)) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "审核结果不合法，仅支持 3 通过 / 4 驳回");
        }
        List<Long> taskIds = dto.getInstanceTaskIdList();
        List<ApprovalDao.TaskRow> tasks = dao.findTasks(taskIds, actor.enterpriseId());
        if (tasks.size() != taskIds.size()) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "部分任务不存在或不属于当前企业");
        }
        // 审核前校验：任务须处于待审/审核中，且当前员工是其处理人
        for (ApprovalDao.TaskRow task : tasks) {
            if (task.auditStatus() != 1 && task.auditStatus() != PROCESSING) {
                throw new ResponseStatusException(HttpStatus.CONFLICT, "存在已处理的任务，请刷新后重试");
            }
            if (!dao.isTaskHandler(task.instanceTaskId(), actor.enterpriseId(), actor.employeeId())) {
                throw new ResponseStatusException(HttpStatus.FORBIDDEN, "无权审核该任务");
            }
        }
        // 逐条更新任务状态（CAS，任一失败则抛异常触发整批回滚）
        String remark = dto.getAuditRemark();
        for (ApprovalDao.TaskRow task : tasks) {
            int updated = dao.updateTaskStatus(task.instanceTaskId(), actor.enterpriseId(),
                    task.auditStatus(), auditStatus, remark);
            if (updated != 1) {
                throw new ResponseStatusException(HttpStatus.CONFLICT, "任务状态已变化，请刷新后重试");
            }
        }
        // 实例状态联动：按实例去重后处理
        List<Long> instanceIds = tasks.stream().map(ApprovalDao.TaskRow::instanceId).distinct().toList();
        for (Long instanceId : instanceIds) {
            if (auditStatus == 3) {
                // 通过：该实例已无待办任务时，实例置为通过
                if (dao.countPendingTasks(instanceId, actor.enterpriseId()) == 0) {
                    dao.updateInstanceStatusById(instanceId, actor.enterpriseId(), 3);
                }
            } else {
                // 驳回：实例置为驳回
                dao.updateInstanceStatusById(instanceId, actor.enterpriseId(), 4);
            }
        }
    }

    private Instance findApproval(Long instanceId, EmployeeIdentity actor, boolean lock) {
        return dao.find(instanceId, actor.enterpriseId(), lock)
                .orElseThrow(() -> new ResponseStatusException(HttpStatus.NOT_FOUND, "审批不存在"));
    }

    private void checkParticipant(Instance approval, EmployeeIdentity actor) {
        if (approval.initiatorId() != actor.employeeId() && !dao.isParticipant(approval, actor.employeeId())) {
            throw new ResponseStatusException(HttpStatus.FORBIDDEN, "无权访问这条审批");
        }
    }

    private static String statusLabel(int status) {
        return switch (status) {
            case 1 -> "待审核";
            case PROCESSING -> "审核中";
            case 3 -> "审核通过";
            case 4 -> "审核驳回";
            case 5 -> "抄送";
            case CANCELED -> "已撤销";
            default -> "未知状态";
        };
    }

    private static String flowTypeLabel(int type) {
        return switch (type) {
            case 1 -> "运单调度审核";
            case 2 -> "油卡充值审核";
            case 3 -> "付款审核";
            case 4 -> "收款审核";
            default -> "未知审批类型";
        };
    }
}
