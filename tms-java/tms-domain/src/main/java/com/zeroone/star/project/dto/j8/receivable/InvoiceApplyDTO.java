package com.zeroone.star.project.dto.j8.receivable;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.math.BigDecimal;
import java.util.List;
/**
 * <p>
 * 描述：申请开票入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Violet Evergarden
 * @version 1.0.0
 */

@Data
@Schema(description = "申请开票入参")
public class InvoiceApplyDTO {

    @Schema(description = "收款单ID集合", defaultValue = "")
    @NotNull(message = "收款单ID集合不能为空")
    private List<Long> receiveOrderIds;

    @Schema(description = "发票类型", defaultValue = "1")
    @NotNull(message = "发票类型不能为空")
    private Integer invoiceType;

    @Schema(description = "发票种类", defaultValue = "1")
    @NotNull(message = "发票种类不能为空")
    private Integer invoiceKindType;

    @Schema(description = "开票金额", defaultValue = "")
    @NotNull(message = "开票金额不能为空")
    private BigDecimal invoiceAmount;

    @Schema(description = "开票抬头", defaultValue = "")
    private String invoiceName;

    @Schema(description = "纳税人识别号", defaultValue = "")
    private String invoiceNo;

    @Schema(description = "开票电话", defaultValue = "")
    private String invoicePhone;

    @Schema(description = "开票银行", defaultValue = "")
    private String invoiceBankName;

    @Schema(description = "开户行号", defaultValue = "")
    private String invoiceBankNo;

    @Schema(description = "开票地址", defaultValue = "")
    private String invoiceAddress;

    @Schema(description = "快递单号", defaultValue = "")
    private String courierNumber;

    @Schema(description = "附件", defaultValue = "")
    private String attachment;
}
