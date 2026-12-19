package com.zeroone.star.project.vo.j10.customer_service.cost;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;
import org.apache.fesod.sheet.annotation.write.style.HeadFontStyle;
import org.apache.fesod.sheet.annotation.write.style.HeadRowHeight;
import org.apache.fesod.sheet.annotation.write.style.HeadStyle;
import org.apache.fesod.sheet.enums.BooleanEnum;
import org.apache.fesod.sheet.enums.poi.BorderStyleEnum;
import org.apache.fesod.sheet.enums.poi.FillPatternTypeEnum;
import org.apache.fesod.sheet.enums.poi.HorizontalAlignmentEnum;
import org.apache.fesod.sheet.enums.poi.VerticalAlignmentEnum;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：客服成本导出VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j10组
 * @version 1.0.0
 */
@Schema(description = "客服成本导出VO")
@Data
@ColumnWidth(18)
@HeadRowHeight(24)
@HeadFontStyle(fontHeightInPoints = 12, bold = BooleanEnum.TRUE, color = 9)
@HeadStyle(
        fillPatternType = FillPatternTypeEnum.SOLID_FOREGROUND,
        fillForegroundColor = 54,
        horizontalAlignment = HorizontalAlignmentEnum.CENTER,
        verticalAlignment = VerticalAlignmentEnum.CENTER,
        borderLeft = BorderStyleEnum.THIN,
        borderRight = BorderStyleEnum.THIN,
        borderTop = BorderStyleEnum.THIN,
        borderBottom = BorderStyleEnum.THIN
)
public class CustomerServiceCostExportVo {

    @ExcelProperty(value = {"客服成本明细表", "员工姓名"}, index = 0)
    private String employeeName;

    @ExcelProperty(value = {"客服成本明细表", "收款金额"}, index = 1)
    private BigDecimal receiveAmount;

    @ExcelProperty(value = {"客服成本明细表", "应付金额"}, index = 2)
    private BigDecimal payableAmount;

    @ExcelProperty(value = {"客服成本明细表", "工资"}, index = 3)
    private BigDecimal salaryAmount;

    @ExcelProperty(value = {"客服成本明细表", "车费"}, index = 4)
    private BigDecimal carCostAmount;

    @ExcelProperty(value = {"客服成本明细表", "税费"}, index = 5)
    private BigDecimal taxAmount;

    @ExcelProperty(value = {"客服成本明细表", "费用支出"}, index = 6)
    private BigDecimal expenseAmount;

    @ExcelProperty(value = {"客服成本明细表", "利润"}, index = 7)
    private BigDecimal profitAmount;

    @ExcelProperty(value = {"客服成本明细表", "利润率"}, index = 8)
    private BigDecimal profitRate;
}
