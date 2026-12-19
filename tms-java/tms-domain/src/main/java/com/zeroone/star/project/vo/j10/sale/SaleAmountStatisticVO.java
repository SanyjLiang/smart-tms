package com.zeroone.star.project.vo.j10.sale;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelIgnore;
import org.apache.fesod.sheet.annotation.ExcelIgnoreUnannotated;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：销售收入成本明细表返回数据
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Data
@ExcelIgnoreUnannotated
@Schema(description = "销售收入成本明细表返回数据")
public class SaleAmountStatisticVO {

    @ExcelProperty("员工姓名")
    @ColumnWidth(14)
    @Schema(description = "员工姓名")
    private String employeeName;

    @ExcelProperty("业务应收")
    @ColumnWidth(14)
    @Schema(description = "业务应收")
    private BigDecimal receiveAmount;

    @ExcelProperty("业务应付")
    @ColumnWidth(14)
    @Schema(description = "业务应付")
    private BigDecimal payableAmount;

    @ExcelProperty("费用支出")
    @ColumnWidth(14)
    @Schema(description = "费用支出")
    private BigDecimal expenseAmount;

    @ExcelProperty("税金")
    @ColumnWidth(14)
    @Schema(description = "税金")
    private BigDecimal taxAmount;

    @ExcelProperty("毛利润")
    @ColumnWidth(14)
    @Schema(description = "毛利润")
    private BigDecimal profitAmount;

    @ExcelProperty("毛利率")
    @ColumnWidth(12)
    @Schema(description = "毛利率")
    private BigDecimal profitRate;

    @ExcelIgnore
    @Schema(description = "员工ID")
    private Long employeeId;

    @ExcelIgnore
    @Schema(description = "司机工资")
    private BigDecimal salaryAmount;

    @ExcelIgnore
    @Schema(description = "在途费用")
    private BigDecimal carCostAmount;
}
