package com.zeroone.star.project.vo.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import java.math.BigDecimal;
import lombok.Data;

/**
 * 订单货物展示信息。
 *
 * @author j9
 */
@Data
@Schema(description = "订单货物展示信息")
public class OrderGoodsVO {

    /**
     * 获取参考前端用作货物行键的标识。
     *
     * @return 订单货物ID，与orderGoodsId一致
     */
    @Schema(description = "前端货物行键，与orderGoodsId一致", example = "190002",
            accessMode = Schema.AccessMode.READ_ONLY)
    public Long getGoodsId() {
        return orderGoodsId;
    }

    /** 订单货物ID。 */
    @Schema(description = "订单货物ID", example = "190002")
    private Long orderGoodsId;

    /** 货物类型字典编码。 */
    @Schema(description = "货物类型字典编码", example = "0100")
    private String goodsType;

    /** 货物名称。 */
    @Schema(description = "货物名称", example = "木材")
    private String goodsName;

    /** 货物量，最多三位小数。 */
    @Schema(description = "货物量，最多三位小数", example = "20.000")
    private BigDecimal goodsQuantity;

    /** 货物单位：10-车，20-箱，30-件，40-吨。 */
    @Schema(description = "货物单位：10-车，20-箱，30-件，40-吨", example = "40", allowableValues = {"10", "20", "30", "40"})
    private Integer goodsUnit;

    /** 货物备注。 */
    @Schema(description = "货物备注", example = "轻拿轻放")
    private String remark;

    /** 货物类型名称。 */
    @Schema(description = "货物类型名称", example = "木材")
    private String goodsTypeName;

    /** 剩余未分配货物量。 */
    @Schema(description = "剩余未分配货物量", example = "10.000")
    private BigDecimal remainGoodsQuantity;
}
