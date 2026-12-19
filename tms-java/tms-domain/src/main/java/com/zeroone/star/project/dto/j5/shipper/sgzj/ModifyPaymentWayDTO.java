package com.zeroone.star.project.dto.j5.shipper.sgzj;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

@Data
@Schema(description = "修改银行账户")
public class ModifyPaymentWayDTO {
    @NotNull(message = "账户ID不能为空")
    @Schema(description = "账户ID")
    private Long paymentWayId;
    @Schema(description = "货主ID")
    private Long shipperId;
    @Schema(description = "支付方式：0 银行卡，1 微信，2 支付宝")
    private Integer paymentType;
    @Schema(description = "银行名称")
    private String bankName;
    @Schema(description = "开户支行名称")
    private String bankBranchName;
    @Schema(description = "账户名")
    private String accountName;
    @Schema(description = "账号")
    private String accountNumber;
    @Schema(description = "付款二维码")
    private String payImage;
    @Schema(description = "收款二维码")
    private String receiveImage;
    @Schema(description = "是否为公户")
    private Integer publicAccountFlag;
    @Schema(description = "附件")
    private String attachment;
    @Schema(description = "是否默认")
    private Integer defaultFlag;
}