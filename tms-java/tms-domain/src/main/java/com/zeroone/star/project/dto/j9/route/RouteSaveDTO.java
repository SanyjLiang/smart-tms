package com.zeroone.star.project.dto.j9.route;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Digits;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.PositiveOrZero;
import lombok.Data;
import lombok.EqualsAndHashCode;
import java.math.BigDecimal;

@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "新增或修改运输路线的表单")
public class RouteSaveDTO extends RoutePlanDTO {

    @NotNull(message = "里程不能为空")
    @PositiveOrZero(message = "里程不能为负数")
    @Digits(integer = 9, fraction = 2, message = "里程最多 9 位整数和 2 位小数")
    @Schema(description = "最终确认的里程（千米）", example = "90.00")
    private BigDecimal mileage;

    @Schema(description = "路线状态：false-启用，true-禁用。新增省略时默认启用，修改省略时保留原状态",
            example = "false")
    private Boolean disabledFlag;

    @Override
    @NotBlank(message = "路线名称不能为空")
    public String getTransportRouteName() {
        return super.getTransportRouteName();
    }
}
