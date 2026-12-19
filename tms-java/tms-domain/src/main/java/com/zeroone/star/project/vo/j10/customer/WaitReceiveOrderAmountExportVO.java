package com.zeroone.star.project.vo.j10.customer;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.vo.j10.common.BaseExportVO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelIgnoreUnannotated;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;
import org.springframework.format.annotation.DateTimeFormat;

import java.math.BigDecimal;
import java.time.LocalDate;

/**
 * 待收款订单导出VO
 */
@Data
@Schema(description = "待收款订单导出VO")
@ExcelIgnoreUnannotated
public class WaitReceiveOrderAmountExportVO extends BaseExportVO {

    @Schema(description = "收款单号", example = "SK202603280003")
    @ExcelProperty(value = "收款单号", index = 0)
    private String receiveOrderNumber;

    @Schema(description = "货主名称", example = "李四")
    @ExcelProperty(value = "货主名称", index = 1)
    @ColumnWidth(30)
    private String consignor;

    @Schema(description = "应收合计", example = "1200.00")
    @ExcelProperty(value = "开票/应收金额", index = 2)
    private BigDecimal totalAmount;

    @Schema(description = "已销金额", example = "200.00")
    @ExcelProperty(value = "回款金额", index = 3)
    private BigDecimal verificationAmount;

    @Schema(description = "未销金额", example = "1000.00")
    @ExcelProperty(value = "应收款余额", index = 4)
    private BigDecimal waitReceiveAmount;

    @Schema(description = "账期", example = "2026-10-01")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @ExcelProperty(value = "账期", index = 5)
    @org.apache.fesod.sheet.annotation.format.DateTimeFormat("yyyy-MM-dd")
    private LocalDate accountPeriodDate;

    @Schema(description = "逾期天数", example = "2")
    @ExcelProperty(value = "逾期天数", index = 6)
    private Integer overdueDays;

    @Schema(description = "负责人名字", example = "张三")
    @ExcelProperty(value = "销售", index = 7)
    private String managerName;
}
