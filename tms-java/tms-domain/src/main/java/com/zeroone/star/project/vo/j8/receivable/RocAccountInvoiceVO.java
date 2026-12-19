package com.zeroone.star.project.vo.j8.receivable;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述： 导出财务开票的VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 影
 * @version 1.0.0
 */

@Schema(description = "导出财务开票VO")
@Data
public class RocAccountInvoiceVO {

    @Schema(description = "起运地", example = "河南省洛阳市", requiredMode = Schema.RequiredMode.REQUIRED)
    private String containerLocation;

    @Schema(description = "到达地", example = "北京市北京城区", requiredMode = Schema.RequiredMode.REQUIRED)
    private String receiveAddress;

    @Schema(description = "运输工具种类", example = "公路运输", requiredMode = Schema.RequiredMode.REQUIRED)
    private String vehicleType;

    @Schema(description = "运输工具牌号", example = "京A88888", requiredMode = Schema.RequiredMode.REQUIRED)
    private String vehicleNumber;

    @Schema(description = "运输货物名称", example = "器材", requiredMode = Schema.RequiredMode.REQUIRED)
    private String goodsName;

    @Schema(description = "运单号", example = "TYD202603280028", requiredMode = Schema.RequiredMode.REQUIRED)
    private String waybillId;

    @Schema(description = "计算方式", example = "车", requiredMode = Schema.RequiredMode.REQUIRED)
    private String goodsUnit;

    @Schema(description = "结算数量", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer goodsQuantity;

    @Schema(description = "运输费", example = "8800", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal carCostAmount;

    @Schema(description = "税率", example = "9.00%", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal taxPoint;

    @Schema(description = "税额", example = "792", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal taxAmount;


}




