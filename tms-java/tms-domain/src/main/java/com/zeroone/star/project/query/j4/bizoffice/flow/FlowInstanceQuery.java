package com.zeroone.star.project.query.j4.bizoffice.flow;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.time.LocalDateTime;

/**
 * 审批列表分页+条件查询
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
@Schema(description = "审批列表分页+条件查询")
public class FlowInstanceQuery extends PageQuery {

    //查询类型：待我处理、我收到的、我发起的
    @Schema(description = "查询类型（1：待我处理，2：我收到的，3：我发起的）", example = "1", requiredMode = Schema.RequiredMode.REQUIRED,
            type = "integer", format = "int32")
    @NotNull(message = "查询类型不能为空")
    private Integer queryType = 1;

    //查询关键字
    @Schema(description = "查询关键字（申请备注/申请人/审核单号/客商名称/司机信息）", example = "admin",requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String keyWords;

    //审核类型，但是在数据库中对应表的注释中写的是流程类型，表的字段也是flow_type
    @Schema(description = "流程类型（1 运单调度审核，2 油卡充值审核，3 付款审核，4 收款审核）", example = "1", requiredMode = Schema.RequiredMode.NOT_REQUIRED,
            type = "integer", format = "int32")
    private Integer flowType;

    @Schema(description = "创建时间的开始时间", example = "2023-01-01 00:00:00", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private LocalDateTime  startTime;

    @Schema(description = "创建时间的结束时间", example = "2023-01-01 00:00:00", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private LocalDateTime endTime;

    //所有审批状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销
    @Schema(description = "审批状态（0 表示全部，1 待审核，2 审核中，3 通过，4 驳回，5 抄送，9 撤销）", example = "1", requiredMode = Schema.RequiredMode.REQUIRED,
            type = "integer", format = "int32")
    @NotNull(message = "审核状态不能为空")
    private Integer auditStatus = 0;

    //页码和每页大小父类中定义了
}
