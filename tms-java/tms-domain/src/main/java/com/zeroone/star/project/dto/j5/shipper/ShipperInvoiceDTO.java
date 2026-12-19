package com.zeroone.star.project.dto.j5.shipper;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>
 * 描述：货主开票信息，对应 zo_tms.t_shipper_invoice（不含 deleted_flag 与审计字段）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Data
@Schema(description = "货主开票信息")
public class ShipperInvoiceDTO {

    @Schema(description = "开票信息ID，新增时不传，修改时必传")
    private Long invoiceId;

    @Schema(description = "货主ID，t_shipper_invoice.shipper_id")
    private Long shipperId;

    @Schema(description = "纳税人识别号，t_shipper_invoice.invoice_no")
    @Size(max = 50, message = "纳税人识别号最多50个字符")
    private String invoiceNo;

    @Schema(description = "开票抬头，t_shipper_invoice.invoice_name")
    @Size(max = 100, message = "开票抬头最多100个字符")
    private String invoiceName;

    @Schema(description = "开票电话，t_shipper_invoice.invoice_phone")
    @Size(max = 50, message = "开票电话最多50个字符")
    private String invoicePhone;

    @Schema(description = "开票银行，t_shipper_invoice.invoice_bank_name")
    @Size(max = 100, message = "开票银行最多100个字符")
    private String invoiceBankName;

    @Schema(description = "银行账号，t_shipper_invoice.invoice_bank_account")
    @Size(max = 50, message = "银行账号最多50个字符")
    private String invoiceBankAccount;

    @Schema(description = "开户行号，t_shipper_invoice.invoice_bank_no")
    @Size(max = 50, message = "开户行号最多50个字符")
    private String invoiceBankNo;

    @Schema(description = "开户行地址，t_shipper_invoice.invoice_bank_address")
    @Size(max = 500, message = "开户行地址最多500个字符")
    private String invoiceBankAddress;

    @Schema(description = "中征码，t_shipper_invoice.loan_card_no")
    @Size(max = 100, message = "中征码最多100个字符")
    private String loanCardNo;

    @Schema(description = "开票地址，t_shipper_invoice.invoice_address")
    @Size(max = 500, message = "开票地址最多500个字符")
    private String invoiceAddress;

    @Schema(description = "附件，t_shipper_invoice.attachment")
    private String attachment;

    @Schema(description = "禁用状态：0未禁用 1禁用", example = "0")
    private Integer disableFlag;
}
