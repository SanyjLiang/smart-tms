package com.zeroone.star.project.dto.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>描述：订单货物明细（字段对齐 t_order_goods 表）</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author jager
 * @version 1.0.0
 */
@Data
@Schema(description = "订单货物明细")
public class OrderGoodsItemDTO {

    @Schema(description = "货物明细ID（新增时为空）", example = "8001")
    private Long orderGoodsId;

    @Schema(description = "货物名称", example = "钢材", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "货物名称不能为空")
    private String goodsName;

    @Schema(description = "货物类型", example = "金属", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "货物类型不能为空")
    private String goodsType;

    @Schema(description = "货物数量", example = "20.000")
    @NotNull(message = "货物数量不能为空")
    @DecimalMin(value = "0", message = "货物数量不能为负数")
    private BigDecimal goodsQuantity;

    @Schema(description = "货物单位(字典)", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "货物单位不能为空")
    private Integer goodsUnit;

    @Schema(description = "备注", example = "易碎品")
    private String remark;
}