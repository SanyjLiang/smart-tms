package com.zeroone.star.tmsShipper.service.impl;

/**
 * @author 严家星
 * @version 1.0.0
 * @date 2026/11/26
 */
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.tmsShipper.entity.ShipperContact;
import com.zeroone.star.tmsShipper.mapper.ShipperContactMapper;
import com.zeroone.star.tmsShipper.service.ShipperContactService;
import org.springframework.stereotype.Service;

@Service
public class ShipperContactServiceImpl extends ServiceImpl<ShipperContactMapper, ShipperContact> implements ShipperContactService {
}

