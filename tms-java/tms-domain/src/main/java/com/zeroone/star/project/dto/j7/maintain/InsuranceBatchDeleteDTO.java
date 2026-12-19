package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.util.List;

/**
 * <p>
 * 描述：批量删除保险信息入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author yuji
 * @version 1.0.0
 */
@Data
@Schema(description = "批量删除保险信息入参")
public class InsuranceBatchDeleteDTO {

    @Schema(description = "保险ID列表", example = "[1001,1002]",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "保险ID列表不能为空")
    private List<@NotNull(message = "保险ID不能为空") Long> insuranceIds;
}
