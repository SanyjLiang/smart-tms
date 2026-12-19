package com.zeroone.star.project.vo.j10.customer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;

/**
 * <p>
 * 描述：客户毛利明细分页结果（返回给前端）
 * </p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j10组-Eye
 * @version 1.0.1
 */
@Data
@Schema(description = "客户毛利明细，每行一个客户信息（无数据时为空数组）")
@ColumnWidth(18)
public class CustomerGrossProfitDetailsVO {

    @ExcelProperty("客户名称")
    @Schema(description = "客户名称", example = "易运科技有限公司")
    private String customerName;

    @ExcelProperty("自有车应收")
    @Schema(description = "自有车应收", example = "0.00")
    private Double selfVehicleReceivables;

    @ExcelProperty("挂靠车应收")
    @Schema(description = "挂靠车应收", example = "0.00")
    private Double affiliatedVehicleReceivables;

    @ExcelProperty("外派车应收")
    @Schema(description = "外派车应收", example = "12500.00")
    private Double outsourcedVehicleReceivables;

    @ExcelProperty("应收总计")
    @Schema(description = "应收总计", example = "12500.00")
    private Double totalReceivables;

    @ExcelProperty("未开票金额")
    @Schema(description = "未开票金额（应收总计 − 已开票金额）", example = "12500.00")
    private Double uninvoicedAmount;

    @ExcelProperty("已开票金额")
    @Schema(description = "已开票金额", example = "0.00")
    private Double invoicedAmount;

    @ExcelProperty("自有车单量")
    @Schema(description = "自有车单量", example = "0")
    private Double selfVehicleWaybillCount;

    @ExcelProperty("挂靠车单量")
    @Schema(description = "挂靠车单量", example = "0")
    private Double affiliatedVehicleWaybillCount;

    @ExcelProperty("外派车单量")
    @Schema(description = "外派车单量", example = "1")
    private Double outsourcedVehicleWaybillCount;

    @ExcelProperty("总运单量")
    @Schema(description = "总运单量", example = "1")
    private Double totalWaybills;

    @ExcelProperty("自有车应付")
    @Schema(description = "自有车应付", example = "0.00")
    private Double selfVehiclePayables;

    @ExcelProperty("挂靠车应付")
    @Schema(description = "挂靠车应付", example = "0.00")
    private Double affiliatedVehiclePayables;

    @ExcelProperty("外派车应付")
    @Schema(description = "外派车应付", example = "9500.00")
    private Double outsourcedVehiclePayables;

    @ExcelProperty("应付总计")
    @Schema(description = "应付总计", example = "9500.00")
    private Double totalPayables;

    @ExcelProperty("司机工资")
    @Schema(description = "司机工资", example = "0.00")
    private Double wages;

    @ExcelProperty("在途费用")
    @Schema(description = "在途费用", example = "0.00")
    private Double inTransitExpenses;

    @ExcelProperty("税金")
    @Schema(description = "税金= 应收 ÷ (1+税点) × 税点", example = "1032.11")
    private Double taxes;

    @ExcelProperty("毛利润")
    @Schema(description = "毛利润（应收−应付−税金）", example = "1967.89")
    private Double grossProfit;

    @ExcelProperty("毛利率（%）")
    @Schema(description = "毛利率（%）（毛利润÷应收×100）", example = "15.74")
    private Double grossProfitMargin;

    @ExcelProperty("所属销售")
    @Schema(description = "所属销售（业务负责人）", example = "张三")
    private String salesperson;

}
