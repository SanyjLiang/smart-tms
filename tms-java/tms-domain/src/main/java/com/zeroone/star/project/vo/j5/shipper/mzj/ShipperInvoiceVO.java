package com.zeroone.star.project.vo.j5.shipper.mzj;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：开票信息, 用于编辑页回显
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Data
@Schema(description = "开票信息, 用于编辑页回显")
public class ShipperInvoiceVO {

    @Schema(description = "开票信息id, 编辑提交时必须回传; 不传会被当成新增")
    private Long invoiceId;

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

    @Schema(description = "禁用状态: 0未禁用 1禁用")
    private Integer disableFlag;

    @Schema(description = "附件")
    private String attachment;

}
