package com.zeroone.star.project.vo.j5.shipper;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：货主开票信息（t_shipper_invoice）
 * </p>
 *
 * @author 严家星
 * @version 1.0.0
 * @date 2026/11/21
 */
@Data
@Schema(description = "货主开票信息")
public class InvoiceVO {

    @Schema(description = "开票信息id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long invoiceId;

    @Schema(description = "纳税人识别号", example = "91310115MA1G8XXXXXX")
    private String invoiceNo;

    @Schema(description = "开票抬头", example = "XX物流有限公司")
    private String invoiceName;

    @Schema(description = "开票电话", example = "13800138000")
    private String invoicePhone;

    @Schema(description = "开票银行", example = "中国工商银行遵义分行")
    private String invoiceBankName;

    @Schema(description = "银行账号", example = "62220224020XXXXXXXX")
    private String invoiceBankAccount;

    @Schema(description = "开户行号", example = "102703000001")
    private String invoiceBankNo;

    @Schema(description = "开户行地址", example = "贵州省遵义市红花岗区XX路XX号")
    private String invoiceBankAddress;

    @Schema(description = "中征码", example = "31010120240000XXXX")
    private String loanCardNo;

    @Schema(description = "开票地址", example = "贵州省遵义市红花岗区XX产业园")
    private String invoiceAddress;

    @Schema(description = "附件", example = "https://xxx/file/xxx.pdf")
    private String attachment;

    @Schema(description = "禁用标识 1禁用 0正常", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer disableFlag;

}