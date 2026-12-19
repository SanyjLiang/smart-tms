package com.zeroone.star.tmsShipper.service.PayServices.implsgzj;

import com.zeroone.star.project.dto.j5.shipper.sgzj.ModifyPaymentWayDTO;
import com.zeroone.star.tmsShipper.entity.PaymentWay_sgjz;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

/**
 * <p>
 * 描述：银行账户对象转换器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 闪光炸鸡
 * @version 1.0.0
 */
@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsPaymentWayMapper {
    /**
     * ModifyPaymentWayDTO 对象转换为 PaymentWay 对象
     * @param dto 修改银行账户 DTO
     * @return PaymentWay 对象
     */
    PaymentWay_sgjz modifyPaymentWayDtoToPaymentWay(ModifyPaymentWayDTO dto);
}
