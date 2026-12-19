package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.impl;

import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.mzj.*;
import com.zeroone.star.tmsShipper.entity.mzj.*;
import com.zeroone.star.tmsShipper.mapper.mzjmapper.ShipperDetailMapper;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.GetShipperDetailService_mzj;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.ShipperConvertMapper_mzj;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.List;

/**
 * <p>
 * 描述：获取货主详细信息, 查子表部分用于编辑页回显
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Service
@Transactional(rollbackFor = Exception.class)
public class GetShipperDetailServiceImpl_mzj implements GetShipperDetailService_mzj {

    @Resource
    ShipperConvertMapper_mzj convertMapper;

    @Resource
    ShipperDetailMapper shipperDetailMapper;

    @Override
    public ShipperDetailVO getShipperDetailMessage(Long shipperId) {
        if(shipperId == null){
            throw new IllegalArgumentException("货主id不能为空");
        }

        /* 查主表 */
        TShipper shipper = shipperDetailMapper.selectById(shipperId);
        if(shipper == null){
            throw new IllegalArgumentException("货主不存在");
        }

        ShipperDetailVO vo = convertMapper.shipperToDetailVO(shipper);

        /* 查联表字段 */
        if(shipper.getEnterpriseId() != null){
            Long enterpriseId = shipper.getEnterpriseId();
            String enterpriseName = shipperDetailMapper.selectEnterpriseName(enterpriseId);
            vo.setEnterpriseName(enterpriseName);
        }
        if(shipper.getManagerId() != null){
            Long managerId = shipper.getManagerId();
            String employeeName = shipperDetailMapper.selectEmployeeName(managerId);
            vo.setManagerName(employeeName);
        }
        if(shipper.getCustomerServiceId() != null){
            Long customerServiceId = shipper.getCustomerServiceId();
            String employeeName = shipperDetailMapper.selectEmployeeName(customerServiceId);
            vo.setCustomerServiceName(employeeName);
        }
        List<Integer> shipperTypeList = shipperDetailMapper.selectShipperTypes(shipperId);
        vo.setShipperTypeList(shipperTypeList);


        /* 查子表, 给编辑页回显用, 查询回显忽略以下内容 */
        List<TShipperContact> contacts = shipperDetailMapper.selectContactList(shipperId);
        List<ShipperContactVO> contactVOList = convertMapper.contactListToVOList(contacts);
        vo.setContactList(contactVOList);

        List<TShipperInvoice> invoices = shipperDetailMapper.selectInvoiceList(shipperId);
        List<ShipperInvoiceVO> invoiceVOList = convertMapper.invoiceListToVOList(invoices);
        vo.setInvoiceList(invoiceVOList);

        List<TShipperPaymentWay> paymentWays = shipperDetailMapper.selectPaymentWayList(shipperId);
        List<ShipperPaymentWayVO> paymentWayVOList = convertMapper.paymentWayListToVOList(paymentWays);
        vo.setPaymentWayList(paymentWayVOList);

        List<TShipperMailAddress> mailAddresses = shipperDetailMapper.selectMailAddressList(shipperId);
        List<ShipperMailAddressVO> mailAddressVOList = convertMapper.mailAddressListToVOList(mailAddresses);
        vo.setMailAddressList(mailAddressVOList);

        return vo;
    }

}
