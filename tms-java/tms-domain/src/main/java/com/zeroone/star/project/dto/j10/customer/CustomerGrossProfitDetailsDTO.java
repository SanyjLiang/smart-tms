package com.zeroone.star.project.dto.j10.customer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：客户毛利明细行
 * </p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j10组-Eye
 * @version 1.0.1
 */
@Data
@Schema(description = "客户毛利明细行")
public class CustomerGrossProfitDetailsDTO {

    @Schema(description = "客户（货主）ID", example = "8")
    private Long shipperId;

    @Schema(description = "客户名称", example = "易运科技有限公司")
    private String customerName;

    @Schema(description = "自有车应收", example = "0.00")
    private Double selfVehicleReceivables;

    @Schema(description = "挂靠车应收", example = "0.00")
    private Double affiliatedVehicleReceivables;

    @Schema(description = "外派车应收", example = "12500.00")
    private Double outsourcedVehicleReceivables;

    @Schema(description = "应收总计", example = "12500.00")
    private Double totalReceivables;

    @Schema(description = "未开票金额（应收总计 − 已开票金额）", example = "12500.00")
    private Double uninvoicedAmount;

    @Schema(description = "已开票金额", example = "0.00")
    private Double invoicedAmount;

    @Schema(description = "自有车单量", example = "0")
    private Double selfVehicleWaybillCount;

    @Schema(description = "挂靠车单量", example = "0")
    private Double affiliatedVehicleWaybillCount;

    @Schema(description = "外派车单量", example = "1")
    private Double outsourcedVehicleWaybillCount;

    @Schema(description = "总运单量", example = "1")
    private Double totalWaybills;

    @Schema(description = "自有车应付", example = "0.00")
    private Double selfVehiclePayables;

    @Schema(description = "挂靠车应付", example = "0.00")
    private Double affiliatedVehiclePayables;

    @Schema(description = "外派车应付", example = "9500.00")
    private Double outsourcedVehiclePayables;

    @Schema(description = "应付总计", example = "9500.00")
    private Double totalPayables;

    @Schema(description = "司机工资", example = "0.00")
    private Double wages;

    @Schema(description = "在途费用", example = "0.00")
    private Double inTransitExpenses;

    @Schema(description = "税金= 应收 ÷ (1+税点) × 税点", example = "1032.11")
    private Double taxes;

    @Schema(description = "毛利润（应收−应付−税金）", example = "1967.89")
    private Double grossProfit;

    @Schema(description = "毛利率（%）（毛利润÷应收×100）", example = "15.74")
    private Double grossProfitMargin;

    @Schema(description = "所属销售（业务负责人）", example = "张三")
    private String salesperson;
}
