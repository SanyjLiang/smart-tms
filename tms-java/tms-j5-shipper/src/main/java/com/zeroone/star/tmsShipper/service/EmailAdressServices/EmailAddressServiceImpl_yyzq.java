package com.zeroone.star.tmsShipper.service.EmailAdressServices;

import com.zeroone.star.project.dto.j5.shipper.UpdateShipperEmailDTO;
import com.zeroone.star.tmsShipper.entity.yiyezhiqiu.MailAddress;
import com.zeroone.star.tmsShipper.mapper.yyzqmapper.MailAddressMapper_yyzq;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;

@Service
public class EmailAddressServiceImpl_yyzq implements EmailAddressService_yyzq{
    @Resource
    private MailAddressMapper_yyzq mapper;

    @Override
    public int deleteEmailAddress(Integer id) {
        return mapper.deleteById(id);
    }

    @Override
    public int updateEmailAddress(UpdateShipperEmailDTO dto) {
        if (dto == null || dto.getMailAddressId() == null) {
            return 0;
        }
        MailAddress entity = EmailAddressConvert.INSTANCE.toEntity(dto);
        return mapper.updateById(entity);
    }
}
