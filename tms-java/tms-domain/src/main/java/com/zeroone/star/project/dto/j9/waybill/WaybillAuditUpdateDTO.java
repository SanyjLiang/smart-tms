package com.zeroone.star.project.dto.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;

import java.io.Serializable;

/**
 * 修改运单审核状态参数。
 * 数据库表 t_waybill的audit_status字段
 */
@Data
@Schema(description = "修改运单审核状态参数")
public class WaybillAuditUpdateDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @Schema(description = "运单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

    @NotNull(message = "审核状态不能为空")
    @Schema(description = "审核状态：1-待审核，2-审核中，3-审核通过，4-审核驳回，5-已抄送，9-审核撤销",
            example = "3", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer auditStatus;
}
