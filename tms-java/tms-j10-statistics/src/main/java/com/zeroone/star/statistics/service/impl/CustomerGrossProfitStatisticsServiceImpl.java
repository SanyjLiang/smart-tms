package com.zeroone.star.statistics.service.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.customer.CustomerGrossProfitDetailsDTO;
import com.zeroone.star.project.query.j10.customer.CustomerProfitFilterQuery;
import com.zeroone.star.project.query.j10.customer.CustomerProfitQuery;
import com.zeroone.star.project.vo.j10.customer.CustomerGrossProfitStatisticsVO;
import com.zeroone.star.statistics.entity.CustomerGrossProfitDetailsDO;
import com.zeroone.star.statistics.mapper.CustomerGrossProfitMapper;
import com.zeroone.star.statistics.service.CustomerGrossProfitStatisticsService;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;

import java.math.BigDecimal;
import java.math.RoundingMode;
import java.util.List;
import java.util.function.Function;

/**
 * <p>
 * 描述：客户毛利统计业务层实现
 * </p>
 * <p>
 * 指标口径：
 * 应收 = sum(receive_amount)；应付 = sum(payable_amount)；工资 = sum(salary_amount)
 * 税金 = sum(receive_amount / (1 + tax_point / 100) * tax_point / 100)
 * 毛利 = sum(profit_amount)（已由运单表按 应收-应付-税金 算好）
 * 毛利率 = 毛利 / 应收 * 100，保留 2 位小数
 * 三档按车辆经营方式 t_vehicle.business_mode 划分：1自有 2挂靠 3外派
 * </p>
 *
 * @author j10组-Eye
 * @version 1.0.2
 */
@Service
public class CustomerGrossProfitStatisticsServiceImpl implements CustomerGrossProfitStatisticsService {

    /** 运单状态：50 作废，统计时排除 */
    private static final int WAYBILL_STATUS_CANCELED = 50;

    @Resource
    private CustomerGrossProfitMapper customerProfitMapper;

    @Resource
    private msCustomerGrossProfitMapper msMapper;

    @Override
    public List<CustomerGrossProfitDetailsDTO> queryCustomerGrossProfitList(CustomerProfitFilterQuery query) {
        query.setExcludeStatus(WAYBILL_STATUS_CANCELED);
        List<CustomerGrossProfitDetailsDO> list = customerProfitMapper.selectProfitList(query);
        fillProfitPoint(list);
        return msMapper.toDTOList(list);
    }

    @Override
    public PageDTO<CustomerGrossProfitDetailsDTO> queryCustomerGrossProfitPage(CustomerProfitQuery query) {
        query.setExcludeStatus(WAYBILL_STATUS_CANCELED);
        Page<CustomerGrossProfitDetailsDO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        customerProfitMapper.selectProfitPage(page, query);
        fillProfitPoint(page.getRecords());

        PageDTO<CustomerGrossProfitDetailsDTO> result = new PageDTO<>();
        result.setPageIndex(page.getCurrent());
        result.setPageSize(page.getSize());
        result.setTotal(page.getTotal());
        result.setPages(page.getPages());
        result.setRows(msMapper.toDTOList(page.getRecords()));
        return result;
    }

    @Override
    public CustomerGrossProfitStatisticsVO queryCustomerGrossProfitStatistics(CustomerProfitFilterQuery query) {
        List<CustomerGrossProfitDetailsDTO> list = queryCustomerGrossProfitList(query);

        CustomerGrossProfitStatisticsVO vo = new CustomerGrossProfitStatisticsVO();
        double receivables = sumOf(list, CustomerGrossProfitDetailsDTO::getTotalReceivables);
        double profit = sumOf(list, CustomerGrossProfitDetailsDTO::getGrossProfit);

        vo.setTotalReceivables(receivables);
        vo.setTotalPayables(sumOf(list, CustomerGrossProfitDetailsDTO::getTotalPayables));
        vo.setUninvoicedAmount(sumOf(list, CustomerGrossProfitDetailsDTO::getUninvoicedAmount));
        vo.setTotalWaybills(sumOf(list, CustomerGrossProfitDetailsDTO::getTotalWaybills));
        vo.setWages(sumOf(list, CustomerGrossProfitDetailsDTO::getWages));
        vo.setInTransitExpenses(sumOf(list, CustomerGrossProfitDetailsDTO::getInTransitExpenses));
        vo.setTaxes(sumOf(list, CustomerGrossProfitDetailsDTO::getTaxes));
        vo.setGrossProfit(profit);
        vo.setGrossProfitMargin(margin(profit, receivables));
        return vo;
    }

    /**
     * 补算毛利率：毛利 / 应收 * 100，应收为 0 时返回 0
     */
    private void fillProfitPoint(List<CustomerGrossProfitDetailsDO> list) {
        if (list == null) {
            return;
        }
        for (CustomerGrossProfitDetailsDO item : list) {
            BigDecimal received = item.getTotalReceived();
            BigDecimal profit = item.getTotalProfit();
            item.setProfitPoint(marginOf(profit, received));
        }
    }

    private BigDecimal marginOf(BigDecimal profit, BigDecimal received) {
        if (profit == null || received == null || received.compareTo(BigDecimal.ZERO) == 0) {
            return BigDecimal.ZERO;
        }
        return profit.multiply(BigDecimal.valueOf(100))
                .divide(received, 2, RoundingMode.HALF_UP);
    }

    private Double margin(double profit, double received) {
        if (received == 0) {
            return 0.0;
        }
        return BigDecimal.valueOf(profit).multiply(BigDecimal.valueOf(100))
                .divide(BigDecimal.valueOf(received), 2, RoundingMode.HALF_UP)
                .doubleValue();
    }

    /**
     * 空值安全的求和，列表为空或字段为 null 时返回 0
     */
    private double sumOf(List<CustomerGrossProfitDetailsDTO> list,
                         Function<CustomerGrossProfitDetailsDTO, Double> getter) {
        if (list == null || list.isEmpty()) {
            return 0D;
        }
        double total = 0D;
        for (CustomerGrossProfitDetailsDTO item : list) {
            Double value = getter.apply(item);
            if (value != null) {
                total += value;
            }
        }
        return total;
    }
}
