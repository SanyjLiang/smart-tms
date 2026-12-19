package com.zeroone.star.project.vo.j10.customer;

import com.zeroone.star.project.vo.j10.common.BaseExportVO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.math.BigDecimal;

/**
 * 客户日报导出VO
 */
@Data
@Schema(description = "客户日报导出VO")
public class CustomerDailyExportVO extends BaseExportVO {

    @ExcelProperty(value = "货主名称", index = 0)
    @Schema(description = "货主名称", example = "上海某某物流有限公司")
    private String consignor;

    @ExcelProperty(value = "运单数量", index = 1)
    @Schema(description = "运单数量", example = "12")
    private Integer waybillCount;

    @ExcelProperty(value = "异常运单数量", index = 2)
    @Schema(description = "异常运单数量", example = "0")
    private Integer cancelOrderCount;

    @ExcelProperty(value = "应收金额", index = 3)
    @Schema(description = "应收金额", example = "12500.00")
    private BigDecimal receiveAmount;

    @ExcelProperty(value = "运费金额", index = 4)
    @Schema(description = "运费金额", example = "9800.00")
    private BigDecimal freightAmount;

    @ExcelProperty(value = "异常金额", index = 5)
    @Schema(description = "异常金额", example = "0.00")
    private BigDecimal exceptionAmount;

    @ExcelProperty(value = "司机工资", index = 6)
    @Schema(description = "司机工资", example = "1500.00")
    private BigDecimal salaryAmount;

    @ExcelProperty(value = "在途费用", index = 7)
    @Schema(description = "在途费用", example = "320.50")
    private BigDecimal carCostAmount;

    @ExcelProperty(value = "税率", index = 8)
    @Schema(description = "税率", example = "0.09")
    private BigDecimal taxRate;

    @ExcelProperty(value = "利润", index = 9)
    @Schema(description = "利润", example = "880.50")
    private BigDecimal profitAmount;

    @ExcelProperty(value = "去年同期运单数量", index = 10)
    @Schema(description = "去年同期运单数量", example = "10")
    private Integer lastYearWaybillCount;

    @ExcelProperty(value = "去年同期下单金额", index = 11)
    @Schema(description = "去年同期下单金额", example = "11000.00")
    private BigDecimal lastYearWaybillReceiveAmount;

    @ExcelProperty(value = "比例", index = 12)
    @Schema(description = "比例", example = "12")
    private String rate;

    @ExcelProperty(value = "应收账款金额", index = 13)
    @Schema(description = "应收账款金额", example = "12500.00")
    private BigDecimal receiveCostAmount;

    @ExcelProperty(value = "已开票金额", index = 14)
    @Schema(description = "已开票金额", example = "10000.00")
    private BigDecimal invoiceAmount;

    @ExcelProperty(value = "未开票金额", index = 15)
    @Schema(description = "未开票金额", example = "2500.00")
    private BigDecimal waitInvoiceAmount;

    @ExcelProperty(value = "未回收金额", index = 16)
    @Schema(description = "未回收金额", example = "2500.00")
    private BigDecimal unRecoveredAmount;

    @ExcelProperty(value = "业务负责人", index = 17)
    @Schema(description = "业务负责人", example = "张三")
    private String managerName;
}
