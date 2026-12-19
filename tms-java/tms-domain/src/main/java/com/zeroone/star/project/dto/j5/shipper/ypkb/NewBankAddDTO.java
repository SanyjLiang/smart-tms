package com.zeroone.star.project.dto.j5.shipper.ypkb;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "新增银行账户")
public class NewBankAddDTO {
    @Schema(description = "货主ID", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long shipperId;
    @Schema(description = "收付款方式")
    private String paymentType;
    @Schema(description = "是否公户, 0不是公户", example = "0")
    private String publicAccountFlag;
    @Schema(description = "开户名")
    private String accountName;
    @Schema(description = "银行账号")
    private String accountNumber;
    @Schema(description = "银行名称")
    private String bankName;
    @Schema(description = "支行名称")
    private String bankBranchName;
    @Schema(description = "收款二维码")
    private String receiveImage;
    @Schema(description = "附件")
    private String attachment;
}