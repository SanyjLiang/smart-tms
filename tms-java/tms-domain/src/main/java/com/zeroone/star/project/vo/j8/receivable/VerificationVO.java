package com.zeroone.star.project.vo.j8.receivable;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：待核销列表
 * </p>
 * <p>对应表 t_receive_order（收款单）+ t_shipper、t_receive_order_invoice、t_employee 关联</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@Schema(description = "待核销列表")
public class VerificationVO {

    @Schema(description = "收款单ID", example = "1")
    private Long receiveOrderId;

    @Schema(description = "收款单号", example = "TMS-RO-20261118-001")
    private String receiveOrderNumber;

    @Schema(description = "货主名称（t_shipper.consignor）", example = "深圳某某物流有限公司")
    private String shipperName;

    @Schema(description = "货主简称（t_shipper.short_name）", example = "某某物流")
    private String shortName;

    @Schema(description = "是否需要开票：0-不需要，1-需要", example = "1")
    private Integer makeInvoiceFlag;

    @Schema(description = "受票方抬头（t_receive_order_invoice.invoice_name）", example = "深圳某某物流有限公司")
    private String invoiceName;

    @Schema(description = "开票状态", example = "1")
    private Integer invoiceStatus;

    @Schema(description = "业务负责人（t_shipper.manager_id）", example = "张三")
    private String managerName;

    @Schema(description = "逾期天数（负数表示未到期）", example = "205")
    private Integer overdueDays;

    @Schema(description = "运费总额", example = "8500.0000")
    private BigDecimal totalShippingCost;

    @Schema(description = "异常费用总额", example = "300.0000")
    private BigDecimal totalAbnormalCost;

    @Schema(description = "应收总额（t_receive_order.total_amount）", example = "8800.0000")
    private BigDecimal totalReceivables;

    @Schema(description = "已核销金额（SUM(verification_amount)）", example = "1.0000")
    private BigDecimal writtenOffAmount;

    @Schema(description = "未核销金额（应收总额 - 已核销金额）", example = "8799.0000")
    private BigDecimal unwrittenOffAmount;

    @Schema(description = "业务日期（账单月份）", example = "2026年03月")
    private String businessDate;

    @Schema(description = "账期到期日（t_receive_order.account_period_date）", example = "2026-04-27 00:00:00")
    private String accountPeriodDate;

    @Schema(description = "核销状态", example = "0")
    private Integer verificationFlag;

    @Schema(description = "对账备注（t_receive_order.check_remark）", example = "金额核对无误")
    private String checkRemark;

    @Schema(description = "对账单附件地址（t_receive_order.bill_attachment）", example = "group1/M00/00/00/bill.pdf")
    private String billAttachment;

    @Schema(description = "对账凭证地址（t_receive_order.check_attachment）", example = "group1/M00/00/00/check.pdf")
    private String checkAttachment;

    @Schema(description = "创建人", example = "saber")
    private String createUserName;

    @Schema(description = "创建时间", example = "2026-11-18 10:00:00")
    private String createTime;
}
