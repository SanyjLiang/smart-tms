package com.zeroone.star.statistics.service;

import com.zeroone.star.project.query.j10.customer.CustomerOrderFilterQuery;
import com.zeroone.star.project.query.j10.customer.CustomerOrderQuery;
import com.zeroone.star.project.vo.j10.customer.CustomerNewStatisticsVO;
import com.zeroone.star.project.vo.j10.customer.CustomerOrderStatisticsVO;
import com.zeroone.star.statistics.enums.CustomerOrderStatisticTypeEnum;

import java.util.List;

/**
 * “客户新增”和“客户下单”服务层接口
 *
 * @author Jacobzp
 */
public interface CustomerStatisticsService {

    /**
     * 按年份和销售负责人统计企业每月新增客户数量。
     */
    CustomerNewStatisticsVO statisticsNewCustomers(long enterpriseId, int year, List<Long> managerIds);

    /**
     * 查询客户订单量或运单量的分页明细和全量月合计。
     */
    CustomerOrderStatisticsVO statisticsCustomerOrders(long enterpriseId, CustomerOrderQuery query,
                                                        CustomerOrderStatisticTypeEnum statisticType);

    /**
     * 生成全部匹配客户的下单月统计工作簿。
     */
    byte[] exportCustomerOrders(long enterpriseId, CustomerOrderFilterQuery query,
                                CustomerOrderStatisticTypeEnum statisticType);
}
