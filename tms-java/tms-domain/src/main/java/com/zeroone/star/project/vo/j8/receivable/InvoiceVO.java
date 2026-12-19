/**
 * <p>
 * 描述：发票信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Violet Evergarden
 * @version 1.0.0
 */

package com.zeroone.star.project.vo.j8.receivable;

import com.fasterxml.jackson.annotation.JsonInclude;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
@Data
@JsonInclude(JsonInclude.Include.ALWAYS)
@Schema(description = "发票信息")
public class InvoiceVO {

    @Schema(description = "开票信息ID", example = "1")
    private Long receiveOrderInvoiceId;

    @Schema(description = "收款单号", example = "SK202603280012")
    private String receiveOrderNumber;

    @Schema(description = "发票类型", example = "1")
    private Integer invoiceType;

    @Schema(description = "发票种类", example = "1")
    private Integer invoiceKindType;

    @Schema(description = "开票金额", example = "1000")
    private BigDecimal invoiceAmount;

    @Schema(description = "开票抬头", example = "某某物流有限公司")
    private String invoiceName;

    @Schema(description = "纳税人识别号", example = "91370000MA1XXXXX1X")
    private String invoiceNo;

    @Schema(description = "开票状态，默认1", example = "1")
    private Integer invoiceStatus;

    @Schema(description = "快递单号", example = "SF1234567890")
    private String courierNumber;

    // ==================== 列表页补充列（前端反馈第 17 条）====================

    @Schema(description = "货主简称（t_shipper.short_name）", example = "某某物流")
    private String shipperName;

    @Schema(description = "税点（t_receive_order.tax_point）", example = "0.09")
    private BigDecimal taxPoint;

    @Schema(description = "开票地址", example = "深圳市南山区XX大厦")
    private String invoiceAddress;

    @Schema(description = "开户行号", example = "102584000014")
    private String invoiceBankNo;

    @Schema(description = "开票银行", example = "中国工商银行深圳分行")
    private String invoiceBankName;

    @Schema(description = "对账单附件（t_receive_order.bill_attachment）", example = "group1/M00/00/00/bill.pdf")
    private String billAttachment;

    @Schema(description = "创建人", example = "admin")
    private String createUserName;

    @Schema(description = "创建时间", example = "2026-11-24 10:00:00")
    private String createTime;
}
