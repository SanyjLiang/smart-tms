package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.zeroone.star.project.query.j5.shipper.zzh.ShipperNameQuery;
import com.zeroone.star.project.vo.j5.shipper.zzh.ShipperNameVO;
import com.zeroone.star.tmsShipper.entity.zzh.ZzhUserHolder;
import com.zeroone.star.tmsShipper.entity.zzh.TShipper;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.TShipperMapper_zzh;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.GetShipperNameService;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.util.ArrayList;
import java.util.List;

@Service
@RequiredArgsConstructor
public class GetShipperNameServiceImpl implements GetShipperNameService {

    private final TShipperMapper_zzh shipperMapper;
    private final ZzhUserHolder zzhUserHolder;

    @Override
    public List<ShipperNameVO> getShipperName(ShipperNameQuery condition) {
        Long enterpriseId = requireEnterpriseId();
        int limit = condition.getLimit() == null ? 20 : condition.getLimit();
        LambdaQueryWrapper<TShipper> wrapper = new LambdaQueryWrapper<>();
        wrapper.select(TShipper::getShipperId, TShipper::getShortName, TShipper::getConsignor)
                .eq(TShipper::getEnterpriseId, enterpriseId)
                .eq(TShipper::getDisableFlag, 0);
        if (StringUtils.hasText(condition.getKeyword())) {
            String keyword = condition.getKeyword().trim();
            wrapper.and(query -> query
                    .like(TShipper::getConsignor, keyword)
                    .or()
                    .like(TShipper::getShortName, keyword)
                    .or()
                    .like(TShipper::getCreateUserName, keyword));
        }
        wrapper.orderByDesc(TShipper::getCreateTime)
                .orderByDesc(TShipper::getShipperId)
                .last("LIMIT " + limit);

        List<TShipper> records = shipperMapper.selectList(wrapper);
        List<ShipperNameVO> result = new ArrayList<>(records.size());
        for (TShipper shipper : records) {
            ShipperNameVO vo = new ShipperNameVO();
            vo.setShipperId(shipper.getShipperId());
            vo.setShortName(shipper.getShortName());
            vo.setConsignor(shipper.getConsignor());
            result.add(vo);
        }
        return result;
    }

    private Long requireEnterpriseId() {
        return zzhUserHolder.getEnterpriseId();
    }
}
