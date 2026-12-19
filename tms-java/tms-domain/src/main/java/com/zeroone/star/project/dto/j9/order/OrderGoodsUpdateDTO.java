package com.zeroone.star.project.dto.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.util.List;

/**
 * <p>描述：修改货物入参</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author jager
 * @version 1.0.0
 */
@Data
@Schema(description = "修改货物入参")
public class OrderGoodsUpdateDTO {

    @Schema(description = "订单ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "订单ID不能为空")
    private Long orderId;

    @Schema(description = "货物列表", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "货物列表不能为空")
    @Valid
    private List<OrderGoodsItemDTO> goodsList;
}