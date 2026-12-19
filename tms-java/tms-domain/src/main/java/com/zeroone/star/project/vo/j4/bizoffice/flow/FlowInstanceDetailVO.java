package com.zeroone.star.project.vo.j4.bizoffice.flow;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;
import java.util.List;
/**
 *审批详情显示对象（含审批流程时间线与评论区）
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
@Schema(description = "审批详情显示对象")
public class FlowInstanceDetailVO {
    /**
     * 审核类型（名字）
     */
    @Schema(description = "审核类型（运单调度审核 油卡充值审核 付款审核 收款审核）", example = "运单调度审核", requiredMode = Schema.RequiredMode.REQUIRED)
    private String flowTypeName;

    /**
     * 当前节点ID（发布评论用）
     */
    @Schema(description = "当前节点ID（发布评论用）", example = "89", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long currentTaskId;

    /**
     * 业务单号
     */
    @Schema(description = "业务单号", example = "YD20261127", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String businessCode;

    /**
     * 审批流程节点（各节点处理记录，来自流程实例任务记录表）
     */
    @Schema(description = "审批流程线", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<AuditRecord> auditRecordList;

    /**
     * 审批流程节点记录，只有这里用到，逻辑上也有父子关系，就搞成内部类了
     */
    @Data
    @AllArgsConstructor
    @NoArgsConstructor
    @Schema(description = "审批流程节点记录")
    public static class AuditRecord {

        /**
     * 节点记录ID（审核用）
         */
    @Schema(description = "节点记录ID（审核用）", example = "89", requiredMode = Schema.RequiredMode.REQUIRED)
        private Long instanceTaskId;

        /**
         * 任务名称
         */
        @Schema(description = "任务名称", example = "审批节点", requiredMode = Schema.RequiredMode.REQUIRED)
        private String taskName;

        /**
         * 处理人名称
         */
        @Schema(description = "处理人名称", example = "刁杜", requiredMode = Schema.RequiredMode.REQUIRED)
        private String handlerName;

        /**
         * 审核状态（待审核 审核中 通过 驳回 抄送 撤销）
         */
        @Schema(description = "审核状态", example = "审核通过", requiredMode = Schema.RequiredMode.REQUIRED)
        private String auditStatus;

        /**
         * 审核备注
         */
        @Schema(description = "审核备注", example = "通过", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
        private String auditRemark;

        /**
         * 处理时间
         */
        @Schema(description = "处理时间", example = "2026-03-28 10:31:23", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
        private String handleTime;

        /**
         * 评论列表（来自审批流评论表）
         */
        @Schema(description = "评论列表", requiredMode = Schema.RequiredMode.REQUIRED)
        private List<CommentVO> commentList;
    }

}
