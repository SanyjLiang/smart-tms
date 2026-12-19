package com.zeroone.star.bizoffice;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.bizoffice.dao.flow.ApprovalDao;
import com.zeroone.star.bizoffice.service.flow.ApprovalActionService;
import com.zeroone.star.bizoffice.service.flow.IFlowService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.flow.AddCommentDTO;
import com.zeroone.star.project.dto.j4.bizoffice.flow.AuditDTO;
import com.zeroone.star.project.query.j4.bizoffice.flow.FlowInstanceQuery;
import com.zeroone.star.project.vo.j4.bizoffice.flow.FlowInstanceVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.http.HttpStatus;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import java.time.LocalDateTime;
import java.util.List;
import java.util.Optional;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：审批流列表与审批动作测试
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class ApprovalTest extends AbstractBizofficeTest {

    @Resource
    IFlowService flowService;

    @Resource
    ApprovalActionService approvalActionService;

    @Resource
    ApprovalDao approvalDao;

    @Test
    @Transactional
    void testListFlowInstances() {
        insertEmployee(BASE_ID, "flow_user");
        insertEmployee(BASE_ID + 1, "other_user");
        insertFlowInstance(BASE_ID + 120, BASE_ID, 1, "90000,90005", 1);
        insertFlowInstance(BASE_ID + 121, BASE_ID + 1, 2, "90001", 3);

        loginAs("flow_user");

        FlowInstanceQuery mine = new FlowInstanceQuery();
        mine.setQueryType(3);
        PageDTO<FlowInstanceVO> minePage = flowService.listFlowInstances(mine);
        System.out.println("我发起的 = " + JSONUtil.toJsonPrettyStr(minePage));
        assertEquals(1, minePage.getTotal());
        assertEquals("运单调度审核", minePage.getRows().get(0).getFlowTypeName());
        assertEquals("待审核", minePage.getRows().get(0).getAuditStatus());
        assertEquals("flow_user", minePage.getRows().get(0).getInitiator(), "发起人应解析为真实姓名");

        FlowInstanceQuery todo = new FlowInstanceQuery();
        todo.setQueryType(1);
        PageDTO<FlowInstanceVO> todoPage = flowService.listFlowInstances(todo);
        System.out.println("待我处理 = " + JSONUtil.toJsonPrettyStr(todoPage));
        assertEquals(1, todoPage.getTotal(), "当前处理人含我时才应查出");
    }

    @Test
    void testListFlowInstancesWithoutLogin() {
        anonymous();
        FlowInstanceQuery query = new FlowInstanceQuery();
        query.setQueryType(1);

        PageDTO<FlowInstanceVO> page = flowService.listFlowInstances(query);
        System.out.println("未登录时的分页 = " + JSONUtil.toJsonStr(page));
        assertEquals(0, page.getTotal());
    }

    @Test
    void testApprovalActionsRequireToken() {
        anonymous();

        ResponseStatusException detail = assertThrows(ResponseStatusException.class,
                () -> approvalActionService.getDetail(BASE_ID + 120));
        assertEquals(HttpStatus.UNAUTHORIZED, detail.getStatusCode());

        ResponseStatusException cancel = assertThrows(ResponseStatusException.class,
                () -> approvalActionService.cancel(BASE_ID + 120));
        assertEquals(HttpStatus.UNAUTHORIZED, cancel.getStatusCode());

        AddCommentDTO comment = new AddCommentDTO();
        comment.setInstanceId(BASE_ID + 120);
        comment.setContent("测试评论");
        ResponseStatusException addComment = assertThrows(ResponseStatusException.class,
                () -> approvalActionService.addComment(comment));
        assertEquals(HttpStatus.UNAUTHORIZED, addComment.getStatusCode());

        AuditDTO audit = new AuditDTO();
        audit.setInstanceTaskIdList(List.of(BASE_ID + 122));
        audit.setAuditStatus(3);
        ResponseStatusException updateAudit = assertThrows(ResponseStatusException.class,
                () -> approvalActionService.updateAudit(audit));
        assertEquals(HttpStatus.UNAUTHORIZED, updateAudit.getStatusCode());
        System.out.println("审批动作无凭证时均返回 401");
    }

    @Test
    @Transactional
    void testApprovalDao() {
        insertEmployee(BASE_ID + 130, "dao_user");
        jdbc.update("""
                INSERT INTO t_employee (employee_id, login_name, login_pwd, actual_name, department_id,
                                        enterprise_id, disabled_flag)
                VALUES (?, ?, ?, ?, ?, ?, ?)
                """, BASE_ID + 131, "dao_user_disabled", "123456", "已停用员工", BASE_ID + 2, ENTERPRISE_ID, 1);

        List<ApprovalDao.EmployeeIdentity> actives = approvalDao.findActiveEmployees("dao_user");
        System.out.println("在职员工 = " + actives);
        assertEquals(1, actives.size());
        assertTrue(approvalDao.findActiveEmployees("dao_user_disabled").isEmpty(), "停用员工不应被查到");

        long instanceId = BASE_ID + 132;
        insertFlowInstance(instanceId, BASE_ID + 130, 3, String.valueOf(BASE_ID + 130), 2);

        Optional<ApprovalDao.Instance> found = approvalDao.find(instanceId, ENTERPRISE_ID, false);
        System.out.println("审批实例 = " + found);
        assertTrue(found.isPresent());
        assertFalse(approvalDao.find(instanceId, ENTERPRISE_ID + 1, false).isPresent(), "跨企业不应查到");

        ApprovalDao.Instance instance = found.get();
        assertEquals("dao_user", instance.initiatorName(), "应带出申请人姓名");

        long instanceTaskId = BASE_ID + 133;
        long flowTaskId = BASE_ID + 141;
        insertFlowInstanceTask(instanceTaskId, instanceId, flowTaskId, String.valueOf(BASE_ID + 130));

        assertTrue(approvalDao.isParticipant(instance, BASE_ID + 130), "处理人应被识别为审批参与人");
        assertFalse(approvalDao.isParticipant(instance, BASE_ID + 999), "非处理人不算参与人");

        List<ApprovalDao.TaskRow> tasks = approvalDao.findTasks(List.of(instanceTaskId), ENTERPRISE_ID);
        System.out.println("待审核任务 = " + tasks);
        assertEquals(1, tasks.size());
        assertTrue(approvalDao.findTasks(List.of(instanceTaskId), ENTERPRISE_ID + 1).isEmpty());
        assertEquals(1, approvalDao.countPendingTasks(instanceId, ENTERPRISE_ID));
    }

    private void insertFlowInstance(long instanceId, long initiatorId, int flowType,
                                    String currentHandlers, int auditStatus) {
        jdbc.update("""
                INSERT INTO t_flow_instance (instance_id, flow_id, enterprise_id, flow_type, audit_status,
                                             initiator_id, current_task_id, current_task_name,
                                             current_handlers, current_handler_names, business_data,
                                             business_code, remark, create_time)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                """, instanceId, BASE_ID + 140, ENTERPRISE_ID, flowType, auditStatus,
                initiatorId, BASE_ID + 141, "审批节点", currentHandlers, "处理人",
                "{}", "BIZ-" + instanceId, "测试审批", LocalDateTime.now());
    }

    private void insertFlowInstanceTask(long instanceTaskId, long instanceId, long taskId, String handlers) {
        jdbc.update("""
                INSERT INTO t_flow_instance_task (instance_task_id, instance_id, flow_id, enterprise_id,
                                                  task_id, task_type, task_name, handlers, handler_names,
                                                  handle_flag, audit_status)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                """, instanceTaskId, instanceId, BASE_ID + 140, ENTERPRISE_ID,
                taskId, 2, "审批节点", handlers, "处理人", 0, 1);
    }
}
