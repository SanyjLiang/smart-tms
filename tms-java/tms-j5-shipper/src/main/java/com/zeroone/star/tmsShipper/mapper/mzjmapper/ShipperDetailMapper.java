package com.zeroone.star.tmsShipper.mapper.mzjmapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.tmsShipper.entity.mzj.*;
import org.apache.ibatis.annotations.Param;

import java.util.List;

public interface ShipperDetailMapper extends BaseMapper<TShipper> {

    String selectEnterpriseName(@Param("enterpriseId") Long enterpriseId);

    String selectEmployeeName(@Param("managerId") Long managerId);

    List<Integer> selectShipperTypes(@Param("shipperId") Long shipperId);

    List<TShipperContact> selectContactList(@Param("shipperId") Long shipperId);

    List<TShipperInvoice> selectInvoiceList(@Param("shipperId") Long shipperId);

    List<TShipperPaymentWay> selectPaymentWayList(@Param("shipperId") Long shipperId);

    List<TShipperMailAddress> selectMailAddressList(@Param("shipperId") Long shipperId);
}
