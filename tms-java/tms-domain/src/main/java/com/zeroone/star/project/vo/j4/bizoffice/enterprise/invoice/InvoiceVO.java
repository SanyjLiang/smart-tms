package com.zeroone.star.project.vo.j4.bizoffice.enterprise.invoice;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * 发票信息显示对象
 */
@Data
@Schema(description = "发票信息显示对象")
public class InvoiceVO {

    @Schema(description = "发票信息ID")
    private Long invoiceId;

    @Schema(description = "开票抬头")
    private String invoiceHeads;

    @Schema(description = "纳税人识别号")
    private String taxpayerIdentificationNumber;

    @Schema(description = "银行账户")
    private String accountNumber;

    @Schema(description = "开户行")
    private String bankName;

    @Schema(description = "禁用状态")
    private Boolean disabledFlag;

    @Schema(description = "备注")
    private String remark;

    @Schema(description = "创建人名称")
    private String createUserName;

    @Schema(description = "创建时间")
    private LocalDateTime createTime;
}