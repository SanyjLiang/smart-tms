package com.zeroone.star.project.dto.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;

/**
 * <p>
 * 新增运单-分配货物参数
 * 对应参考前端 schedule-modal.vue 的 goodsFormList 项
 * </p>
 *
 * @author mie
 * @since 2026-11-21
 */
@Data
@Schema(description = "新增运单-分配货物参数")
public class WaybillGoodsDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 订单货物项ID
     */
    @NotNull(message = "订单货物项不能为空")
    @Schema(description = "订单货物项ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long orderGoodsId;

    /**
     * 本单货物量
     */
    @NotNull(message = "货物量不能为空")
    @Schema(description = "本单货物量", example = "10.500", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal goodsQuantity;

    /**
     * 备注
     */
    @Schema(description = "备注", example = "易碎品")
    private String remark;
}
