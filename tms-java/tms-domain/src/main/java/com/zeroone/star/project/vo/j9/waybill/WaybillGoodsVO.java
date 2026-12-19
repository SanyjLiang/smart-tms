package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/** 运单详细中的货物信息 */
@Data
@Schema(description = "运单货物信息")
public class WaybillGoodsVO {
    @Schema(description = "货物类型", example = "非金属矿石")
    private String goodsTypeName;
    @Schema(description = "货物名称", example = "煤炭")
    private String goodsName;
    @Schema(description = "货物单位编码；对应货物单位字典", example = "40")
    private Integer goodsUnit;
    @Schema(description = "货物数量", example = "30")
    private BigDecimal goodsQuantity;
    @Schema(description = "备注")
    private String remark;
}
