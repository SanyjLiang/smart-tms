package com.zeroone.star.statistics.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.customer.CustomerDailyQuery;
import com.zeroone.star.project.query.j10.customer.WaitReceiveOrderPageQuery;
import com.zeroone.star.project.query.j10.customer_service.CustomerWaybillCountPageQuery;
import com.zeroone.star.project.query.j10.operation.OilCardRatePageQuery;
import com.zeroone.star.project.query.j10.operation.VehicleWaybillStatisticsPageQuery;
import com.zeroone.star.project.vo.j10.customer.CustomerDailyVO;
import com.zeroone.star.project.vo.j10.customer.WaitReceiveOrderAmountVO;
import com.zeroone.star.project.vo.j10.customer_service.CustomerWaybillCountVO;
import com.zeroone.star.project.vo.j10.operation.OilCardRateVO;
import com.zeroone.star.project.vo.j10.operation.VehicleWaybillStatisticsVO;

public interface MultiStatisticsService {

    /**
     *  获取外调比例统计信息
     * @param query
     * @return
     */
    PageDTO<OilCardRateVO> statisticsOilCardRateInfo(OilCardRatePageQuery query);

    /**
     * 获取车辆运单统计信息
     * @param query
     * @return
     */
    PageDTO<VehicleWaybillStatisticsVO> statisticsVehicleWaybillInfo(VehicleWaybillStatisticsPageQuery query);

    /**
     * 分页查询待收款订单数据
     * @param query
     * @return
     */
    PageDTO<WaitReceiveOrderAmountVO> statisticsWaitReceiveOrderInfo(WaitReceiveOrderPageQuery query);

    /**
     * 查询客服一个月中每日的运单数量
     * @param query
     * @return
     */
    PageDTO<CustomerWaybillCountVO> statisticsCustomerWaybillCountInfo(CustomerWaybillCountPageQuery query);

    /**
     * 统计客户一段时间内的订单信息
     * @param query
     * @return
     */
    PageDTO<CustomerDailyVO> statisticsCustomerDailyInfo(CustomerDailyQuery query);
}
