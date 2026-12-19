package com.zeroone.star.project.dto.j5.shipper.zzh;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 描述：新增发票入参
 * @author j5-zzh
 * @version 1.0.0
 */
@Data
@Schema(description = "新增发票信息")
public class NewInvoiceAddDTO {
    @Schema(description = "纳税人识别号")
    private String invoiceNo;
    @Schema(description = "开票抬头")
    private String invoiceName;
    @Schema(description = "开票银行")
    private String invoiceBankName;
    @Schema(description = "银行账号")
    private String invoiceBankAccount;
    @Schema(description = "开户行号")
    private String invoiceBankNo;
    @Schema(description = "开户行地址")
    private String invoiceBankAddress;
    @Schema(description = "开票电话")
    private String invoicePhone;
    @Schema(description = "开票地址")
    private String invoiceAddress;
    @Schema(description = "中征码")
    private String loanCardNo;
    @Schema(description = "禁用状态,0表示未禁用，1表示禁用",example = "0",requiredMode = Schema.RequiredMode.REQUIRED)
    private int disableFlag;
    @Schema(description = "附件")
    private String attachment;
}
