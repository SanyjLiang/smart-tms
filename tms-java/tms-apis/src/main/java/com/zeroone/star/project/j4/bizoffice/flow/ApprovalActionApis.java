package com.zeroone.star.project.j4.bizoffice.flow;

import com.zeroone.star.project.dto.j4.bizoffice.flow.AddCommentDTO;
import com.zeroone.star.project.dto.j4.bizoffice.flow.AuditDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.flow.FlowInstanceDetailVO;
import jakarta.validation.Valid;
import jakarta.validation.constraints.Positive;

/**
 * <p>
 * 描述：审批列表接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author xiaojun
 * @version 1.0.0
 */
public interface ApprovalActionApis {

    /**
     * 审核审批（支持批量）
     * <p>按流程实例任务ID批量审核：传 1 条为单条审核，传多条为批量审核；
     * 审批状态 3 通过、4 驳回，驳回时建议填写审核备注</p>
     *
     * @param dto 审核数据，实例任务ID列表含1条为单条审核，含多条为批量审核
     * @return 审核结果
     */
    JsonVO<Void> updateAudit(AuditDTO dto);

    /**
     * 获取审批详情
     * <p>按流程实例ID查询，返回审批单基本信息、审批时间线（各节点处理人与处理结果）及评论列表</p>
     *
     * @param instanceId 流程实例ID
     * @return 审批详情（含审批时间线与评论）
     */
    JsonVO<FlowInstanceDetailVO> getDetail(@Positive Long instanceId);

    /**
     * 发布评论
     * <p>在指定流程实例的审批详情下追加一条评论，需携带流程实例ID与当前任务ID</p>
     *
     * @param comment 评论数据，含流程实例ID与当前任务ID
     * @return 评论结果
     */
    JsonVO<Void> addComment(@Valid AddCommentDTO comment);

    /**
     * 撤销审批
     * <p>按流程实例ID撤销审批，仅发起人可撤销处于审核中的审批单</p>
     *
     * @param instanceId 流程实例ID
     * @return 撤销结果
     */
    JsonVO<Void> cancel(@Positive Long instanceId);
}
