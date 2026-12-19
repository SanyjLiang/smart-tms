package com.zeroone.star.project.vo.j10.statistics;

import java.math.BigDecimal;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;
import org.apache.fesod.sheet.annotation.write.style.ContentRowHeight;
import org.apache.fesod.sheet.annotation.write.style.HeadRowHeight;

/** 运营日报导出模型，按部门内重置序号，合计行序号填“部门合计”。@author RecursiveEcho */
@Data
@HeadRowHeight(24)
@ContentRowHeight(20)
@ColumnWidth(16)
public class ScheduleDayStatisticExportVO {
    @ExcelProperty(value = "序号", index = 0)
    @ColumnWidth(12)
    private String serialNo;

    @ExcelProperty(value = "员工姓名", index = 1)
    private String employeeName;

    @ExcelProperty(value = "所属部门", index = 2)
    private String departmentName;

    @ExcelProperty(value = "业务所属公司", index = 3)
    @ColumnWidth(26)
    private String enterpriseName;

    @ExcelProperty(value = "运单量", index = 4)
    private Integer waybillCount;

    @ExcelProperty(value = "派车金额", index = 5)
    private BigDecimal freightAmount;

    @ExcelProperty(value = "油卡金额", index = 6)
    private BigDecimal oilCardAmount;

    @ExcelProperty(value = "油卡占比", index = 7)
    private BigDecimal oilCardRate;

    @ExcelProperty(value = "异常数量", index = 8)
    private Integer inCompleteOrderCount;

    @ExcelProperty(value = "去年同期派车量", index = 9)
    @ColumnWidth(18)
    private Integer lastYearWaybillCount;

    @ExcelProperty(value = "去年同期运单金额", index = 10)
    @ColumnWidth(20)
    private BigDecimal lastYearFreightAmount;

    @ExcelProperty(value = "比例", index = 11)
    private BigDecimal rate;

}
