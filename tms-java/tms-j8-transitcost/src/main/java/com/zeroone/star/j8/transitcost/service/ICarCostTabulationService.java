package com.zeroone.star.j8.transitcost.service;

import com.zeroone.star.j8.transitcost.entity.CarCostTabulation;
import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.query.j8.transitcost.CostDailyQuery;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyDetailExportVO;

import java.util.List;

/**
 * <p>
 * 自有车-费用列表 服务类
 * </p>
 *
 * @author Violet Evergarden
 * @since 2026-11-25
 */
public interface ICarCostTabulationService extends IService<CarCostTabulation> {

    /**
     * 查询车辆流水表导出数据（费用日报组）
     *
     * @param query 查询条件（dailyDate 日期、vehicleNumber 车牌号）
     * @return 车辆流水明细列表
     */
    List<CostDailyDetailExportVO> getVehicleFlowList(CostDailyQuery query);
}
