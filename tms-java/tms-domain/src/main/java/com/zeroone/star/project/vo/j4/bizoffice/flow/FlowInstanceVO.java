package com.zeroone.star.project.vo.j4.bizoffice.flow;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.util.Map;

/**
 * 审批列表分页+条件查询结果对象（一行）
 * 最终所有查询结果为该对象的集合
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
@Schema(description = "审批列表查询结果对象")
public class FlowInstanceVO {

    @Schema(description = "主键ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long id;

    //审核类型（名字）
    @Schema(description = "审核类型（运单调度审核 油卡充值审核 付款审核 收款审核）", example = "运单调度审核", requiredMode = Schema.RequiredMode.REQUIRED)
    private String flowTypeName;

    @Schema(description = "业务编号", example = "TYD202603250009", requiredMode = Schema.RequiredMode.REQUIRED)
    private String businessCode;

    /**
     * 摘要：是多个字段，由表中的扩展字段构成
     * 数据库中，扩展字段最多有十对，每一对有值和名称
     * 只需向前端返回非空扩展字段，一般扩展字段就只有三四个是非空的
     * 直接用Map返回给前端，key为扩展字段名称，value为扩展字段值，也算简洁明了
     */
    @Schema(description = "摘要（key为字段名称，value为字段值）", requiredMode = Schema.RequiredMode.REQUIRED)
    private Map<String,String> summary;
    /*private String extendField1;

    private String extendFieldName1;

    private String extendField2;

    private String extendFieldName2;

    private String extendField3;

    private String extendFieldName3;

    private String extendField4;

    private String extendFieldName4;

    private String extendField5;

    private String extendFieldName5;

    private String extendField6;

    private String extendFieldName6;

    private String extendField7;

    private String extendFieldName7;

    private String extendField8;

    private String extendFieldName8;

    private String extendField9;

    private String extendFieldName9;

    private String extendField10;

    private String extendFieldName10;*/

    @Schema(description = "申请备注", example = "无", requiredMode = Schema.RequiredMode.REQUIRED)
    private String remark;

    //申请人
    @Schema(description = "申请人", example = "张三", requiredMode = Schema.RequiredMode.REQUIRED)
    private String initiator;

    //审核状态
    @Schema(description = "审批状态（1 待审核，2 审核中，3 通过，4 驳回，5 抄送，9 撤销）", example = "待审核", requiredMode = Schema.RequiredMode.REQUIRED)
    private String auditStatus;

    //当前处理人
    @Schema(description = "当前处理人", example = "张三", requiredMode = Schema.RequiredMode.REQUIRED)
    private String currentHandlerName;

    //创建时间
    @Schema(description = "创建时间", example = "2026-03-25 10:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    private String createTime;

    //完成时间
    @Schema(description = "流程结束时间（完成时间）", example = "2026-03-25 10:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    private String finishTime;

    //是否可被审核
//    @Schema(description = "是否可被审核", example = "true", requiredMode = Schema.RequiredMode.REQUIRED)
//    private Boolean canAudit;
}
