package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;

@Data
@Schema(description = "保养内容明细")
public class MaintenanceContentDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "保养内容", example = "更换机油", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "保养内容不能为空")
    @Size(max = 200, message = "保养内容长度不能超过200")
    private String maintenanceContent;

    @Schema(description = "保养费用", example = "120.5000", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "保养费用不能为空")
    @DecimalMin(value = "0", message = "保养费用不能为负数")
    private BigDecimal maintenanceAmount;
}
