package com.zeroone.star.project.dto.j5.shipper.jia;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@Schema(description = "修改发票信息")
public class ModifyInvoiceDTO {
    @Schema(description = "收货订单发票ID")
    private Long receiveOrderInvoiceId;
    @Schema(description = "发票类型")
    private Integer invoiceType;
    @Schema(description = "发票种类")
    private Integer invoiceKindType;
    @Schema(description = "发票金额")
    private BigDecimal invoiceAmount;
    @Schema(description = "纳税人识别号")
    private String invoiceNo;
    @Schema(description = "开票抬头")
    private String invoiceName;
    @Schema(description = "开票电话")
    private String invoicePhone;
    @Schema(description = "开票银行")
    private String invoiceBankName;
    @Schema(description = "开户行号")
    private String invoiceBankNo;
    @Schema(description = "开票地址")
    private String invoiceAddress;
    @Schema(description = "发票号码")
    private String invoiceNumber;
    @Schema(description = "发票备注")
    private String invoiceRemark;
    @Schema(description = "发票附件")
    private String invoiceAttachment;
    @Schema(description = "开票时间")
    private LocalDateTime invoiceTime;
}
