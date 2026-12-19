package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.impl;

import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.zeroone.star.project.dto.j5.shipper.ShipperContactDTO;
import com.zeroone.star.project.dto.j5.shipper.ShipperInvoiceDTO;
import com.zeroone.star.project.dto.j5.shipper.ShipperMailAddressDTO;
import com.zeroone.star.project.dto.j5.shipper.ShipperPaymentWayDTO;
import com.zeroone.star.project.dto.j5.shipper.mzj.ShipperUpdateDTO;
import com.zeroone.star.tmsShipper.entity.mzj.*;
import com.zeroone.star.tmsShipper.mapper.mzjmapper.ShipperEditMapper;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.ShipperConvertMapper_mzj;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.UpdateShipperDetailService_mzj;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.ArrayList;
import java.util.List;

/**
 * <p>
 * 描述：修改货主, 包括 联系人/开票信息/银行账户信息/邮寄信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Service
@Transactional(rollbackFor = Exception.class)
public class UpdateShipperDetailServiceImpl_mzj implements UpdateShipperDetailService_mzj {

    @Resource
    ShipperEditMapper shipperEditMapper;

    @Resource
    ShipperConvertMapper_mzj convertMapper;

    @Override
    public void updateShipperDetailMessage(Long shipperId, ShipperUpdateDTO dto) {

        if(shipperId == null || dto == null){
            throw new IllegalArgumentException("货主id与修改内容不能为空");
        }
        if(shipperEditMapper.selectById(shipperId) == null){
            throw new IllegalArgumentException("货主不存在");
        }

        /* 主表部分更新 */
        TShipper shipper = convertMapper.updateDtoToDO(dto);
        shipper.setShipperId(shipperId);
        shipperEditMapper.updateById(shipper);

        /* 业务关系更新 */
        List<TShipperType> typeList = new ArrayList<>();
        if(dto.getShipperTypeList() != null){
            for(Integer type : dto.getShipperTypeList()){
                TShipperType entity = new TShipperType();
                entity.setTypeId(IdWorker.getId());
                entity.setShipperId(shipperId);
                entity.setShipperType(type);
                typeList.add(entity);
            }
        }
        shipperEditMapper.deleteShipperTypeByShipperId(shipperId);
        if(!typeList.isEmpty()){
            shipperEditMapper.insertShipperTypes(typeList);
        }

        /* 联系人更新 */
        List<ShipperContactDTO> contactDTOList = dto.getContactList();
        List<TShipperContact> contacts = convertMapper.contactDTOListToDOList(contactDTOList);
        if(contacts == null){
            contacts = new ArrayList<>();
        }
        for(TShipperContact contact : contacts){
            contact.setContactId(IdWorker.getId());
            contact.setShipperId(shipperId);
        }
        shipperEditMapper.deleteContactByShipperId(shipperId);
        if(!contactDTOList.isEmpty()){
            shipperEditMapper.insertContacts(contacts);
        }

        /* 开票信息 */
        List<ShipperInvoiceDTO> invoiceDTOList = dto.getInvoiceList();
        List<TShipperInvoice> invoices = convertMapper.invoiceDTOListToDOList(invoiceDTOList);
        if (invoices == null) {
            invoices = new ArrayList<>();
        }
        for (TShipperInvoice invoice : invoices) {
            invoice.setInvoiceId(IdWorker.getId());
            invoice.setShipperId(shipperId);
        }
        shipperEditMapper.deleteInvoiceByShipperId(shipperId);
        if (!invoices.isEmpty()) {
            shipperEditMapper.insertInvoices(invoices);
        }

        /* 银行账户 */
        List<ShipperPaymentWayDTO> paymentWayDTOList = dto.getPaymentWayList();
        List<TShipperPaymentWay> paymentWays = convertMapper.paymentWayDTOListToDOList(paymentWayDTOList);
        if (paymentWays == null) {
            paymentWays = new ArrayList<>();
        }
        for (TShipperPaymentWay paymentWay : paymentWays) {
            paymentWay.setPaymentWayId(IdWorker.getId());
            paymentWay.setShipperId(shipperId);
        }
        shipperEditMapper.deletePaymentWayByShipperId(shipperId);
        if (!paymentWays.isEmpty()) {
            shipperEditMapper.insertPaymentWays(paymentWays);
        }

        /* 邮寄地址 */
        List<ShipperMailAddressDTO> mailAddressDTOList = dto.getMailAddressList();
        List<TShipperMailAddress> mailAddresses = convertMapper.mailAddressDTOListToDOList(mailAddressDTOList);
        if (mailAddresses == null) {
            mailAddresses = new ArrayList<>();
        }
        for (TShipperMailAddress mailAddress : mailAddresses) {
            mailAddress.setMailAddressId(IdWorker.getId());
            mailAddress.setShipperId(shipperId);
        }
        shipperEditMapper.deleteMailAddressByShipperId(shipperId);
        if (!mailAddresses.isEmpty()) {
            shipperEditMapper.insertMailAddresses(mailAddresses);
        }
    }

}
