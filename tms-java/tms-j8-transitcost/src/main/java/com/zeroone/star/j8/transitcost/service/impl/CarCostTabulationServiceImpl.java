package com.zeroone.star.j8.transitcost.service.impl;

import com.zeroone.star.j8.transitcost.entity.CarCostTabulation;
import com.zeroone.star.j8.transitcost.mapper.CarCostTabulationMapper;
import com.zeroone.star.j8.transitcost.service.ICarCostTabulationService;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.query.j8.transitcost.CostDailyQuery;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyDetailExportVO;
import org.springframework.stereotype.Service;

import java.util.List;

/**
 * <p>
 * 自有车-费用列表 服务实现类
 * </p>
 *
 * @author Violet Evergarden
 * @since 2026-11-25
 */
@Service
public class CarCostTabulationServiceImpl extends ServiceImpl<CarCostTabulationMapper, CarCostTabulation> implements ICarCostTabulationService {

    @Override
    public List<CostDailyDetailExportVO> getVehicleFlowList(CostDailyQuery query) {
        return baseMapper.selectVehicleFlowList(query);
    }
}
