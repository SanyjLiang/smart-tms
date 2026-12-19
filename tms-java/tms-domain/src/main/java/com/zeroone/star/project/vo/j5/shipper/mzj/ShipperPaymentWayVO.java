package com.zeroone.star.project.vo.j5.shipper.mzj;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：银行账户信息, 用于编辑页回显
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Data
@Schema(description = "银行账户信息, 用于编辑页回显")
public class ShipperPaymentWayVO {

    @Schema(description = "银行账户id, 编辑提交时必须回传; 不传会被当成新增")
    private Long paymentWayId;

    @Schema(description = "收付款方式")
    private Integer paymentType;

    @Schema(description = "是否公户 0否 1是")
    private Integer publicAccountFlag;

    @Schema(description = "开户名")
    private String accountName;

    @Schema(description = "银行账号")
    private String accountNumber;

    @Schema(description = "银行名称")
    private String bankName;

    @Schema(description = "支行名称")
    private String bankBranchName;

    @Schema(description = "附件信息")
    private String attachment;

}
