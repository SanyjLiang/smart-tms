package com.zeroone.star.j8.receivable.excel;

import lombok.Getter;
import lombok.Setter;
import org.apache.fesod.sheet.annotation.ExcelProperty;
import org.apache.fesod.sheet.annotation.write.style.ColumnWidth;

import java.io.Serializable;
import java.math.BigDecimal;

/**
 * <p>
 * 描述：导出待提交核算运单 的 Excel 行模型
 * </p>
 * <p>列的顺序与流程图展示字段一致：运单号、订单号、货主、业务时间、应收/应付/利润、状态</p>
 * <p>由 WaybillMapper.selectExportList 直接映射，不经过 DO，避免把整列运单搬进内存</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
@Getter
@Setter
public class SubmitSettlementExcelRow implements Serializable {

    private static final long serialVersionUID = 1L;

    @ExcelProperty("运单号")
    @ColumnWidth(24)
    private String waybillNumber;

    @ExcelProperty("订单ID")
    @ColumnWidth(20)
    private Long orderId;

    @ExcelProperty("货主名称")
    @ColumnWidth(32)
    private String shipperName;

    @ExcelProperty("业务时间")
    @ColumnWidth(22)
    private String businessDate;

    @ExcelProperty("应收金额")
    @ColumnWidth(16)
    private BigDecimal receiveAmount;

    @ExcelProperty("应付金额")
    @ColumnWidth(16)
    private BigDecimal payableAmount;

    @ExcelProperty("利润总额")
    @ColumnWidth(16)
    private BigDecimal profitAmount;

    @ExcelProperty("运单状态")
    @ColumnWidth(14)
    private String waybillStatusName;

    @ExcelProperty("提交状态")
    @ColumnWidth(12)
    private String submitReceiveStatusName;
}