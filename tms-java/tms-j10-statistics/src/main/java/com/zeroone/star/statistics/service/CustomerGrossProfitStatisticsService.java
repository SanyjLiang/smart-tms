package com.zeroone.star.statistics.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.customer.CustomerGrossProfitDetailsDTO;
import com.zeroone.star.project.query.j10.customer.CustomerProfitFilterQuery;
import com.zeroone.star.project.query.j10.customer.CustomerProfitQuery;
import com.zeroone.star.project.vo.j10.customer.CustomerGrossProfitStatisticsVO;

import java.util.List;

/**
 * <p>
 * 描述：客户毛利统计业务层
 * </p>
 *
 * @author j10组-Eye
 * @version 1.0.2
 */
public interface CustomerGrossProfitStatisticsService {

    /**
     * 按货主查询客户毛利明细（不分页，导出和汇总的基础方法）
     */
    List<CustomerGrossProfitDetailsDTO> queryCustomerGrossProfitList(CustomerProfitFilterQuery query);

    /**
     * 按货主分页查询客户毛利明细
     */
    PageDTO<CustomerGrossProfitDetailsDTO> queryCustomerGrossProfitPage(CustomerProfitQuery query);

    /**
     * 汇总客户毛利
     */
    CustomerGrossProfitStatisticsVO queryCustomerGrossProfitStatistics(CustomerProfitFilterQuery query);
}
