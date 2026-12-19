package com.zeroone.star.project.dto.j4.bizoffice.performance;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.Digits;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;

/**
 * <p>
 * 描述: 修改业绩目标入参。
 * </p>
 * <p>版权: &copy;01星球</p>
 * <p>地址: 01星球总部</p>
 * @author xiaojun
 * @version 1.0.0
 */
@Schema(description = "修改业绩目标入参")
@Data
public class EmployeeSalesTargetModifyDTO  {

    private static final long serialVersionUID = 1L;

    /** 业绩目标主键，必填。对应列 target_id */
    @Schema(description = "业绩目标ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "业绩目标ID不能为空")
    private Long targetId;

    /** 员工ID，必填。对应列 employee_id */
    @Schema(description = "员工ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "员工不能为空")
    private Long employeeId;

    /** 年份，必填，2000-2100。对应列 year */
    @Schema(description = "年份", example = "2026", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "年份不能为空")
    @Min(value = 2000, message = "年份不合法")
    @Max(value = 2100, message = "年份不合法")
    private Integer year;

    /** 月份，必填，1-12。对应列 month */
    @Schema(description = "月份", example = "10", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "月份不能为空")
    @Min(value = 1, message = "月份不合法")
    @Max(value = 12, message = "月份不合法")
    private Integer month;

    /** 业绩目标金额，必填，大于 0，最多 8 位整数 2 位小数。对应列 target decimal(10,2) */
    @Schema(description = "业绩目标金额（元）", example = "280000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "业绩目标不能为空")
    @DecimalMin(value = "0.01", message = "业绩目标必须大于 0")
    @Digits(integer = 8, fraction = 2, message = "业绩目标最多 8 位整数、2 位小数")
    private BigDecimal target;

    /** 备注，选填，最长 255。对应列 remark varchar(255) */
    @Schema(description = "备注", example = "第四季度冲刺目标，环比上浮10%")
    @Size(max = 255, message = "备注长度不能超过 255")
    private String remark;
}