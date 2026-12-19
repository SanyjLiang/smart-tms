package com.zeroone.star.statistics.service.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.customer.CustomerMonthlyCountDTO;
import com.zeroone.star.project.query.j10.customer.CustomerOrderFilterQuery;
import com.zeroone.star.project.query.j10.customer.CustomerOrderQuery;
import com.zeroone.star.project.vo.j10.customer.CustomerNewStatisticsVO;
import com.zeroone.star.project.vo.j10.customer.CustomerOrderRowVO;
import com.zeroone.star.project.vo.j10.customer.CustomerOrderStatisticsVO;
import com.zeroone.star.statistics.enums.CustomerOrderStatisticTypeEnum;
import com.zeroone.star.statistics.mapper.CustomerStatisticsMapper;
import com.zeroone.star.statistics.service.CustomerStatisticsService;
import com.zeroone.star.statistics.utils.CustomerOrderExportStyleUtils;
import lombok.RequiredArgsConstructor;
import org.apache.fesod.sheet.FesodSheet;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Isolation;
import org.springframework.transaction.annotation.Transactional;

import java.io.ByteArrayOutputStream;
import java.time.Month;
import java.time.YearMonth;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;

@Service
@RequiredArgsConstructor
public class CustomerStatisticsServiceImpl implements CustomerStatisticsService {

    private final CustomerStatisticsMapper customerStatisticsMapper;

    /**
     * 查询客户新增月统计
     * @param enterpriseId 企业ID
     * @param year 年份
     * @param managerIds 管理者ID
     * @return 每月新增客户数量
     * @author Jacobzp
     */
    @Override
    public CustomerNewStatisticsVO statisticsNewCustomers(long enterpriseId, int year, List<Long> managerIds) {
        // 数据库查询
        List<CustomerMonthlyCountDTO> counts = customerStatisticsMapper.countNewCustomersByMonth(enterpriseId, year, managerIds);
        // 封装结果
        CustomerNewStatisticsVO result = new CustomerNewStatisticsVO();
        result.setMonthList(fillMonthlyCounts(year, counts));
        // 返回结果
        return result;
    }

    /**
     * 客户下单月统计 (包括客户 运单 和 订单)
     * @param enterpriseId 企业ID
     * @param query 查询条件
     * @param statisticType 运单 或 订单
     * @return 每月 订单/运单 笔数
     */
    @Override
    @Transactional(readOnly = true, isolation = Isolation.REPEATABLE_READ) // 开启事务：只读，级别为"可重复读"
    public CustomerOrderStatisticsVO statisticsCustomerOrders(long enterpriseId, CustomerOrderQuery query,
                                                               CustomerOrderStatisticTypeEnum statisticType) {
        int year = query.getYear(); // 查询年份
        String keywordPattern = toCustomerNamePattern(query.getKeywords()); // 查询客户关键词

        // 数据库查询：统计客户总数
        long total = customerStatisticsMapper.countCustomerOrderShippers(enterpriseId, keywordPattern);

        Page<CustomerOrderRowVO> page = new Page<>(query.getPageIndex(), query.getPageSize(), total);

        if (page.getCurrent() <= page.getPages()) {
            // 数据库查询：查询客户 订单/运单 信息
            List<CustomerOrderRowVO> rows = customerStatisticsMapper.queryCustomerOrderPage(
                    enterpriseId, year, keywordPattern, statisticType, page.getSize(), page.offset());
            // 数据填充
            for (CustomerOrderRowVO row : rows) {
                row.setMonthList(fillMonthlyCounts(year, row.getMonthList()));
            }
            page.setRecords(rows);
        }

        // 数据库查询：查询每月 订单/运单 笔数
        List<CustomerMonthlyCountDTO> monthlyTotals = total == 0 ? List.of()
                : customerStatisticsMapper.countCustomerOrderTotals(enterpriseId, year, keywordPattern, statisticType);

        /* 封装结果 */
        CustomerOrderStatisticsVO result = new CustomerOrderStatisticsVO();
        result.setPage(PageDTO.create(page));
        result.setTotalMonthList(fillMonthlyCounts(year, monthlyTotals));

        // 返回结果
        return result;
    }

    /**
     * 导出客户 订单/运单 统计信息
     * @param enterpriseId 企业ID
     * @param query 查询信息
     * @param statisticType 订单/运单
     * @return excel字节
     */
    @Override
    public byte[] exportCustomerOrders(long enterpriseId, CustomerOrderFilterQuery query,
                                       CustomerOrderStatisticTypeEnum statisticType) {
        int year = query.getYear();
        String keywordPattern = toCustomerNamePattern(query.getKeywords());

        // 数据库查询：全量查询客户 订单/运单 信息
        List<CustomerOrderRowVO> customers = customerStatisticsMapper.queryCustomerOrderExportRows(
                enterpriseId, year, keywordPattern, statisticType);

        List<CustomerMonthlyCountDTO> totals = fillMonthlyCounts(year, List.of());
        List<List<String>> headers = new ArrayList<>();
        headers.add(List.of("客户简称"));
        for (CustomerMonthlyCountDTO total : totals) {
            headers.add(List.of(total.getMonth()));
        }

        List<List<Object>> rows = new ArrayList<>(customers.size() + 1);
        for (CustomerOrderRowVO customer : customers) {
            List<CustomerMonthlyCountDTO> months = fillMonthlyCounts(year, customer.getMonthList());
            List<Object> row = new ArrayList<>(headers.size());
            row.add(customer.getShortName());
            for (int index = 0; index < months.size(); index++) {
                long count = months.get(index).getCount();
                row.add(count);
                CustomerMonthlyCountDTO total = totals.get(index);
                total.setCount(total.getCount() + count);
            }
            rows.add(row);
        }

        List<Object> totalRow = new ArrayList<>(headers.size());
        totalRow.add("合计");
        totals.forEach(month -> totalRow.add(month.getCount()));
        rows.add(totalRow);

        // fesod 写入
        ByteArrayOutputStream output = new ByteArrayOutputStream();
        FesodSheet.write(output)
                .head(headers)
                .useDefaultStyle(false)
                .registerWriteHandler(new CustomerOrderExportStyleUtils(rows.size()))
                .sheet("客户下单统计")
                .doWrite(rows);
        return output.toByteArray();
    }

    private static String toCustomerNamePattern(String keywords) {
        if (keywords == null || keywords.isBlank()) {
            return null;
        }
        return "%" + keywords.strip().replace("!", "!!").replace("%", "!%").replace("_", "!_") + "%";
    }

    /**
     * 为某年每月的xx数量填充到monthList中
     * @param year 某年
     * @param counts 每月xx数量
     * @return CustomerMonthlyCountDTO列表
     */
    private static List<CustomerMonthlyCountDTO> fillMonthlyCounts(int year, List<CustomerMonthlyCountDTO> counts) {
        Map<String, Long> countsByMonth = counts.stream()
                .collect(Collectors.toMap(CustomerMonthlyCountDTO::getMonth, CustomerMonthlyCountDTO::getCount));

        List<CustomerMonthlyCountDTO> monthList = new ArrayList<>(12);
        for (Month month : Month.values()) {
            String monthKey = YearMonth.of(year, month).toString();
            CustomerMonthlyCountDTO monthlyCount = new CustomerMonthlyCountDTO();
            monthlyCount.setMonth(monthKey);
            monthlyCount.setCount(countsByMonth.getOrDefault(monthKey, 0L));
            monthList.add(monthlyCount);
        }
        return monthList;
    }
}
