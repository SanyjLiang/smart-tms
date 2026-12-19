package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.Digits;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;

/**
 * <p>
 * 描述：维修内容入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@Data
@Schema(description = "维修内容入参")
public class RepairContentDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "维修内容", example = "补胎", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "维修内容不能为空")
    @Size(max = 200, message = "维修内容长度不能超过200")
    private String repairContent;

    @Schema(description = "维修费用", example = "20.00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "维修费用不能为空")
    @DecimalMin(value = "0.00", message = "维修费用不能为负数")
    @Digits(integer = 7, fraction = 2, message = "维修费用最多7位整数、2位小数")
    private BigDecimal repairAmount;
}
