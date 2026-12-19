package com.zeroone.star.project.dto.j5.shipper.zzh;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * @author j5-zzh
 * @version 1.0.0
 */
@Data
@Schema(description = "新增银行账户信息")
public class BankNewsAddDTO {
    @Schema(description = "收付款方式")
    private String paymentType;
    @Schema(description = "是否公户,0不是公户",example = "0")
    private String publicAccountFlag;
    @Schema(description = "开户名")
    private String invoiceBankName;
    @Schema(description = "银行账号")
    private String invoiceBankAccount;
    @Schema(description = "银行名称")
    private String bankName;
    @Schema(description = "支行名称")
    private String bankBranchName;
    @Schema(description = "收款二维码")
    private String receiveImage;
    @Schema(description = "附件")
    private String attachment;
}
