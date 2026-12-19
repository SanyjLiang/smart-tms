package com.zeroone.star.project.vo.j8.receivable;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：应收核销明细 导出对象
 * </p>
 * <p>粒度：一张收款单一行（含开票信息 + 累计回款/核销）</p>
 * <p>列顺序 = 字段顺序，共 17 列</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@Schema(description = "应收核销明细导出")
public class VerificationExportVO {

    @ExcelProperty("地区")
    @Schema(description = "地区", example = "广东省深圳市")
    private String areaName;

    @ExcelProperty("公司")
    @Schema(description = "公司", example = "智运物流")
    private String enterpriseName;

    @ExcelProperty("是否需要开票")
    @Schema(description = "是否需要开票：是/否", example = "是")
    private String makeInvoiceFlag;

    @ExcelProperty("开票单位/货主")
    @Schema(description = "开票单位/货主（t_shipper.consignor）", example = "快通物流科技有限公司")
    private String shipperName;

    @ExcelProperty("开票日期")
    @Schema(description = "开票日期（t_receive_order_invoice.invoice_time）", example = "2026-03-28")
    private String invoiceDate;

    @ExcelProperty("发票号")
    @Schema(description = "发票号（t_receive_order_invoice.invoice_number），多个用逗号分隔",
            example = "221424214,321245251")
    private String invoiceNumber;

    @ExcelProperty("业务日期")
    @Schema(description = "业务日期（账单月份）", example = "2026年03月")
    private String businessDate;

    @ExcelProperty("开票/应收金额")
    @Schema(description = "开票/应收金额（t_receive_order.total_amount）", example = "8800.0000")
    private BigDecimal receiveAmount;

    @ExcelProperty("回款金额")
    @Schema(description = "回款金额", example = "1.0000")
    private BigDecimal receivedAmount;

    @ExcelProperty("应收款余额")
    @Schema(description = "应收款余额（应收金额 - 已回款）", example = "8799.00")
    private BigDecimal balanceAmount;

    @ExcelProperty("应收帐款到期日")
    @Schema(description = "应收帐款到期日（t_receive_order.account_period_date）", example = "2026-04-27")
    private String accountPeriodDate;

    @ExcelProperty("回款日期")
    @Schema(description = "回款日期（t_receive_order_verification.verification_time）", example = "2026-11-18")
    private String verificationTime;

    @ExcelProperty("核销金额")
    @Schema(description = "核销金额（t_receive_order_verification.verification_amount）", example = "1.0000")
    private BigDecimal verificationAmount;

    @ExcelProperty("资金流水")
    @Schema(description = "资金流水（t_receive_order_verification.sequence_code）", example = "2026111800001")
    private String sequenceCode;

    @ExcelProperty("逾期天数")
    @Schema(description = "逾期天数（负数表示未到期）", example = "205")
    private Integer overdueDays;

    @ExcelProperty("业务人员")
    @Schema(description = "业务人员（t_shipper.manager_id → t_employee.actual_name）", example = "智运")
    private String managerName;

    @ExcelProperty("备注")
    @Schema(description = "备注", example = "")
    private String remark;
}
