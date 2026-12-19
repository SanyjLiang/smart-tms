package com.zeroone.star.statistics.result;

import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;
import java.math.BigDecimal;

@Data
@ColumnWidth(24)
public class SalesReceiveExportRow {
    @ExcelProperty("员工姓名")
    private String employeeName;
    @ExcelProperty("应收金额")
    private BigDecimal receiveAmount;
    @ExcelProperty("应收占比(%)")
    private BigDecimal receiveAmountRate;
}
