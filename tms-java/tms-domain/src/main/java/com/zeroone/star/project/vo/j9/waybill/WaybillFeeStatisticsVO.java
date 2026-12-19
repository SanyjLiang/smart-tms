package com.zeroone.star.project.vo.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * 运单列表费用汇总结果
 */
@Data
@Schema(description = "运单费用合计")
public class WaybillFeeStatisticsVO {

    @Schema(description = "应收金额", example = "48800.00")
    private BigDecimal receiveAmount;

    @Schema(description = "司机工资", example = "0")
    private BigDecimal salaryAmount;

    @Schema(description = "在途费用合计", example = "0")
    private BigDecimal carCostAmount;

    @Schema(description = "应付金额", example = "39800.00")
    private BigDecimal payableAmount;

    @Schema(description = "利润总额", example = "4970.65")
    private BigDecimal profitAmount;
}
