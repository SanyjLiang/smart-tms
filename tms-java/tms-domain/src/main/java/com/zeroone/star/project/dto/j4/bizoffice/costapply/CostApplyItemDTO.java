package com.zeroone.star.project.dto.j4.bizoffice.costapply;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import java.math.BigDecimal;
import jakarta.validation.constraints.DecimalMin;
/**
 * <p>
 * 新建费用-费用申请明细入参DTO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author MaxEliott
 * @Version 1.0.0
 */

@Data
@Schema(description = "费用申请明细入参DTO")
public class CostApplyItemDTO {

    @NotBlank(message = "报销项目不能为空")
    @Schema(description = "报销项目", example = "交通费", requiredMode = Schema.RequiredMode.REQUIRED)
    private String applyItemName;

    @NotNull(message = "报销金额不能为空")
    @DecimalMin(value = "0.01", message = "报销金额必须大于0")
    @Schema(description = "报销金额", example = "200.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal applyAmount;

    @Schema(description = "摘要（备注）", example = "出差", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String remark;

}
