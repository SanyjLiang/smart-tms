package com.zeroone.star.tmsShipper.service.EmailAdressServices;

import com.zeroone.star.project.dto.j5.shipper.UpdateShipperEmailDTO;
import com.zeroone.star.tmsShipper.entity.yiyezhiqiu.MailAddress;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;
import org.mapstruct.factory.Mappers;

@Mapper
public interface EmailAddressConvert {
    EmailAddressConvert INSTANCE = Mappers.getMapper(EmailAddressConvert.class);
    MailAddress toEntity(UpdateShipperEmailDTO dto);
}
