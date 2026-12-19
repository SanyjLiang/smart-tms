package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：修改保险信息入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author yuji
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "修改保险信息入参")
public class InsuranceModifyDTO extends InsuranceAddDTO {

    @Schema(description = "保险ID", example = "1001",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "保险ID不能为空")
    private Long insuranceId;
}
