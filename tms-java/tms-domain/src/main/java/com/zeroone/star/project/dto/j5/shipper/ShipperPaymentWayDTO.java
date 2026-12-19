package com.zeroone.star.project.dto.j5.shipper;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>
 * 描述：货主收付款方式，对应 zo_tms.t_shipper_payment_way（不含 deleted_flag 与审计字段）。
 * 注意：审核状态在 t_shipper.audit_status，创建人在 t_shipper.create_user_id，本表没有这两列。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Data
@Schema(description = "货主收付款方式")
public class ShipperPaymentWayDTO {

    @Schema(description = "收付款方式ID，新增时不传，修改时必传")
    private Long paymentWayId;

    @Schema(description = "货主ID，t_shipper_payment_way.shipper_id")
    private Long shipperId;

    @Schema(description = "支付方式，t_shipper_payment_way.payment_type", example = "0")
    private Integer paymentType;

    @Schema(description = "银行名称，t_shipper_payment_way.bank_name")
    @Size(max = 50, message = "银行名称最多50个字符")
    private String bankName;

    @Schema(description = "开户支行名称，t_shipper_payment_way.bank_branch_name")
    @Size(max = 100, message = "开户支行名称最多100个字符")
    private String bankBranchName;

    @Schema(description = "账户名，t_shipper_payment_way.account_name（表为 NOT NULL，必填）",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "账户名不能为空")
    @Size(max = 100, message = "账户名最多100个字符")
    private String accountName;

    @Schema(description = "账号，t_shipper_payment_way.account_number")
    @Size(max = 50, message = "账号最多50个字符")
    private String accountNumber;

    @Schema(description = "付款二维码等图片信息，t_shipper_payment_way.pay_image")
    private String payImage;

    @Schema(description = "收款二维码等图片信息，t_shipper_payment_way.receive_image")
    private String receiveImage;

    @Schema(description = "是否为公户：0否 1是", example = "0")
    private Integer publicAccountFlag;

    @Schema(description = "附件，t_shipper_payment_way.attachment")
    private String attachment;

    @Schema(description = "是否默认：0否 1是", example = "0")
    private Integer defaultFlag;
}
