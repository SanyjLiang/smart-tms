package com.zeroone.star.project.vo.j5.shipper.mzj;

import com.zeroone.star.project.vo.j5.shipper.GetShipperVO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.util.List;

/**
 * <p>
 * 描述：货主详情(基础信息,业务关系,4个子表), 用于编辑页回显, extends:GetShipperVO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "基于父类附加: 业务关系 & 4个子表, 用于编辑页回显, extends:GetShipperVO")
public class ShipperDetailVO extends GetShipperVO {

    @Schema(description = "业务关系, 0客户 1工厂")
    private List<Integer> shipperTypeList;

    @Schema(description = "联系人列表")
    private List<ShipperContactVO> contactList;

    @Schema(description = "开票信息列表")
    private List<ShipperInvoiceVO> invoiceList;

    @Schema(description = "银行账户列表")
    private List<ShipperPaymentWayVO> paymentWayList;

    @Schema(description = "邮寄地址列表")
    private List<ShipperMailAddressVO> mailAddressList;

}
