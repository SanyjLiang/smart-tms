package com.zeroone.star.tmsShipper.mapper.mzjmapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.tmsShipper.entity.mzj.*;
import org.apache.ibatis.annotations.Param;

import java.util.List;

public interface ShipperEditMapper extends BaseMapper<TShipper> {

    void deleteShipperTypeByShipperId(@Param("shipperId") Long shipperId);

    void insertShipperTypes(@Param("typeList") List<TShipperType> typeList);

    void deleteContactByShipperId(@Param("shipperId") Long shipperId);

    void insertContacts(@Param("contacts") List<TShipperContact> contacts);

    void deleteInvoiceByShipperId(@Param("shipperId") Long shipperId);

    void insertInvoices(@Param("invoices") List<TShipperInvoice> invoices);

    void deletePaymentWayByShipperId(@Param("shipperId") Long shipperId);

    void insertPaymentWays(@Param("paymentWays") List<TShipperPaymentWay> paymentWays);

    void deleteMailAddressByShipperId(@Param("shipperId") Long shipperId);

    void insertMailAddresses(@Param("mailAddresses") List<TShipperMailAddress> mailAddresses);
}
