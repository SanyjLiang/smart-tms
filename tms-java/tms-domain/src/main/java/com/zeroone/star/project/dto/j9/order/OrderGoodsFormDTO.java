package com.zeroone.star.project.dto.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>描述：分配司机时的货物明细</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author jager
 * @version 1.0.0
 */
@Data
@Schema(description = "分配司机-货物明细")
public class OrderGoodsFormDTO {

    @Schema(description = "订单货物明细ID", example = "8001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "订单货物明细ID不能为空")
    private Long orderItemId;

    @Schema(description = "货物量", example = "20.000", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "货物量不能为空")
    @DecimalMin(value = "0", message = "货物量不能为负数")
    private BigDecimal goodsQuantity;

    @Schema(description = "备注", example = "易碎品")
    private String remark;
}