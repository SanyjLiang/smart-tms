package com.zeroone.star.tmsShipper.service.impl;

import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.tmsShipper.entity.ShipperInvoice;
import com.zeroone.star.tmsShipper.mapper.ShipperInvoiceMapper;
import com.zeroone.star.tmsShipper.service.ShipperInvoiceService;
import org.springframework.stereotype.Service;

@Service
public class ShipperInvoiceServiceImpl extends ServiceImpl<ShipperInvoiceMapper, ShipperInvoice> implements ShipperInvoiceService {
}
