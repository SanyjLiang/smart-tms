package com.zeroone.star.tmsShipper.service.EmailAdressServices.implsgzj;

import com.zeroone.star.project.vo.j5.shipper.sgzj.GetMailAddressVO;
import com.zeroone.star.tmsShipper.entity.MailAddress_sgzj;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

/**
 * <p>
 * 描述：邮寄地址对象转换器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 闪光炸鸡
 * @version 1.0.0
 */
@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsMailAddressMapper {
    /**
     * MailAddress 对象转换为 GetMailAddressVO 对象
     * @param entity 邮寄地址实体
     * @return 邮寄信息 VO
     */
    GetMailAddressVO entityToGetMailAddressVO(MailAddress_sgzj entity);
}
