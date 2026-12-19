package com.zeroone.star.project.dto.j10.customer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：客户毛利合计
 * </p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j10组-Eye
 * @version 1.0.0
 */
@Data
@Schema(description = "客户毛利合计")
public class CustomerGrossProfitStatisticsDTO {

    @Schema(description = "应付总计（元）", example = "9500.00")
    private Double totalPayables;

    @Schema(description = "应收总计（元）", example = "12500.00")
    private Double totalReceivables;

    @Schema(description = "未开票金额（元）= 应收总计 − 已开票金额", example = "12500.00")
    private Double uninvoicedAmount;

    @Schema(description = "总运单量", example = "1")
    private Double totalWaybills;

    @Schema(description = "工资合计（元）", example = "0.00")
    private Double wages;

    @Schema(description = "在途费用合计（元）", example = "0.00")
    private Double inTransitExpenses;

    @Schema(description = "税金合计（元）= 应收 ÷ (1+税点) × 税点", example = "1032.11")
    private Double taxes;

    @Schema(description = "毛利润合计（元）= 应收 − 应付 − 税金", example = "1967.89")
    private Double grossProfit;

    @Schema(description = "毛利率（%）= 毛利润 ÷ 应收 × 100", example = "15.74")
    private Double grossProfitMargin;
}
