package com.zeroone.star.tmsShipper.service.ContactShipperServices.Impl;

import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactAddDTO;
import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactDTO;
import com.zeroone.star.project.query.PageQuery;
import com.zeroone.star.project.query.j5.shipper.clrdja.ContactPageQuery;
import com.zeroone.star.tmsShipper.convert.clrdja.MsShipperContactMapper;
import com.zeroone.star.tmsShipper.entity.ShipperContact;
import com.zeroone.star.tmsShipper.mapper.clrdjamapper.TShipperContactMapper;
import com.zeroone.star.tmsShipper.service.ContactShipperServices.ContactService_clrdja;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

@Service
@Slf4j
public class  ContactServiceImpl_clrdja extends ServiceImpl<TShipperContactMapper, ShipperContact> implements ContactService_clrdja {
    @Autowired
    private TShipperContactMapper tShipperContactMapper;
    @Autowired
    private MsShipperContactMapper msMapper;

    /**
     * 查询所有联系人
     * @param pageQuery 分页查询参数
     * @return 联系人列表
     */
    @Override
    public PageDTO<ContactDTO> queryAll(ContactPageQuery pageQuery) {
        log.info("查询所有联系人");
        Page<ShipperContact> page = new Page<>(pageQuery.getPageIndex(), pageQuery.getPageSize());
        QueryWrapper<ShipperContact> queryWrapper = new QueryWrapper<>();
        queryWrapper.eq(true, "shipper_id", pageQuery.getShipperId());
        queryWrapper.orderBy(true, false, "IFNULL('update_time', 'create_time')");
        queryWrapper.orderBy(true, false, "contact_id");
        Page<ShipperContact> shipperContactPage = tShipperContactMapper.selectPage(page, queryWrapper);
        return PageDTO.create(shipperContactPage,
                src -> msMapper.shipperContactToContactDTO(src));
    }

    /**
     * 添加联系人
     * @param contactAddDTO 联系人信息
     * @return 添加结果
     */
    @Override
    public Long addContact(ContactAddDTO contactAddDTO) {
        ShipperContact sc = tShipperContactMapper.selectOne(
                new QueryWrapper<ShipperContact>()
                .eq("shipper_id", contactAddDTO.getShipperId())
                .eq("contact_name", contactAddDTO.getContactName()));
        if (sc != null) {
            log.info("联系人名称重复");
            return null;
        }

        ShipperContact shipperContact = msMapper.contactAddDTOToShipperContact(contactAddDTO);
        tShipperContactMapper.insert(shipperContact);
        Long contactId = shipperContact.getContactId();
        log.info("添加联系人结果：{}", contactId);
        return contactId;
    }
    /**
     * 修改联系人
     * @param contactDTO 联系人信息
     * @return 修改结果
     */

    @Override
    public Integer modifyContact(ContactDTO contactDTO) {
        ShipperContact shipperContact = tShipperContactMapper.selectOne(
                new QueryWrapper<ShipperContact>()
                .eq("contact_id", contactDTO.getContactId()));
        if (shipperContact == null) {
            log.info("联系人不存在");
            return -1;
        }

        shipperContact = msMapper.contactDTOToShipperContact(contactDTO);
        int i = tShipperContactMapper.updateById(shipperContact);
        log.info("修改联系人结果：{}", i);
        return i;
    }
}
