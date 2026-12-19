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
 * 描述：销售日报表返回数据
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Data
@ExcelIgnoreUnannotated
@Schema(description = "销售日报表返回数据")
public class SaleDayStatisticVO {

    @ExcelProperty("序号")
    @ColumnWidth(12)
    @Schema(description = "导出序号，接口查询时为空")
    private String serialNo;

    @ExcelProperty("员工姓名")
    @ColumnWidth(12)
    @Schema(description = "员工姓名")
    private String employeeName;

    @ExcelProperty("所属部门")
    @ColumnWidth(12)
    @Schema(description = "所属部门")
    private String departmentName;

    @ExcelProperty("月指标")
    @ColumnWidth(12)
    @Schema(description = "月指标")
    private BigDecimal targetAmount;

    @ExcelProperty("已完成指标")
    @ColumnWidth(14)
    @Schema(description = "已完成指标")
    private BigDecimal completedAmount;

    @ExcelProperty("未完成指标")
    @ColumnWidth(14)
    @Schema(description = "未完成指标")
    private BigDecimal inCompleteAmount;

    @ExcelProperty("完成比例")
    @ColumnWidth(12)
    @Schema(description = "完成比例")
    private BigDecimal completeRate;

    @ExcelProperty("去年同期月指标")
    @ColumnWidth(16)
    @Schema(description = "去年同期月指标")
    private BigDecimal lastYearTargetAmount;

    @Schema(description = "去年同期已完成指标")
    private BigDecimal lastYearCompletedAmount;

    @ExcelProperty("比例")
    @ColumnWidth(12)
    @Schema(description = "同比比例")
    private BigDecimal rate;

    @ExcelProperty("运单量")
    @ColumnWidth(12)
    @Schema(description = "运单量")
    private Integer waybillCount;

    @Schema(description = "应收金额")
    private BigDecimal receiveAmount;

    @ExcelProperty("运费金额")
    @ColumnWidth(12)
    @Schema(description = "运费金额")
    private BigDecimal freightAmount;

    @ExcelProperty("油卡金额")
    @ColumnWidth(12)
    @Schema(description = "油卡金额")
    private BigDecimal oilCardAmount;

    @ExcelProperty("异常金额")
    @ColumnWidth(12)
    @Schema(description = "异常金额")
    private BigDecimal exceptionAmount;

    @ExcelProperty("司机工资")
    @ColumnWidth(12)
    @Schema(description = "司机工资")
    private BigDecimal salaryAmount;

    @ExcelProperty("在途费用")
    @ColumnWidth(12)
    @Schema(description = "在途费用")
    private BigDecimal carCostAmount;

    @ExcelProperty("税后毛利额")
    @ColumnWidth(14)
    @Schema(description = "税后毛利额")
    private BigDecimal profitAmount;

    @ExcelProperty("毛利率")
    @ColumnWidth(12)
    @Schema(description = "毛利率")
    private BigDecimal profitRate;

    @ExcelIgnore
    @Schema(description = "员工ID")
    private Long employeeId;

    @ExcelIgnore
    @Schema(description = "部门ID")
    private Long departmentId;
}
