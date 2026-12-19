package com.zeroone.star.statistics.service.impl;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.sale.SalesReceiveFilterDTO;
import com.zeroone.star.project.query.j10.sale.SalesReceiveQuery;
import com.zeroone.star.project.query.j10.sale.SalesTargetQuery;
import com.zeroone.star.project.vo.j10.sale.SalesReceiveVO;
import com.zeroone.star.project.vo.j10.sale.SalesTargetVO;
import com.zeroone.star.statistics.entity.EmployeeSalesTargetDO;
import com.zeroone.star.statistics.mapper.SalesStatisticsMapper;
import com.zeroone.star.statistics.result.SalesReceiveExportRow;
import com.zeroone.star.statistics.service.SalesStatisticsService;
import lombok.RequiredArgsConstructor;
import org.apache.fesod.sheet.FesodSheet;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Isolation;
import org.springframework.transaction.annotation.Transactional;
import java.io.ByteArrayOutputStream;
import java.math.BigDecimal;
import java.math.RoundingMode;
import java.time.LocalDateTime;
import java.time.YearMonth;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;

@Service
@RequiredArgsConstructor
@Transactional(readOnly = true, isolation = Isolation.REPEATABLE_READ)
public class SalesStatisticsServiceImpl implements SalesStatisticsService {
    private final SalesStatisticsMapper mapper;
    private final SalesStatisticsConvertMapper converter;

    @Override
    public PageDTO<SalesTargetVO> queryTargets(Long enterpriseId, SalesTargetQuery query) {
        requireEnterprise(enterpriseId);
        long offset = offset(query.getPageIndex(), query.getPageSize());
        if (query.getEmployeeId() != null && query.getEmployeeId() <= 0) {
            throw new IllegalArgumentException("员工ID必须大于0");
        }
        if (query.getYear() == null || query.getYear() < 2021 || query.getYear() > 2099) {
            throw new IllegalArgumentException("年份应在2021至2099之间");
        }
        String roleCode = mapper.selectSalesRoleCode();
        if (roleCode == null || roleCode.isBlank()) {
            throw new IllegalStateException("未配置销售角色sales_role_code");
        }
        long total = mapper.countSalesEmployees(enterpriseId, query.getEmployeeId(), roleCode);
        if (offset >= total) return page(query.getPageIndex(), query.getPageSize(), total, List.of());
        List<SalesTargetVO> rows = mapper.selectSalesEmployees(enterpriseId, query.getEmployeeId(), roleCode, offset, query.getPageSize());
        if (!rows.isEmpty()) {
            List<Long> ids = rows.stream().map(SalesTargetVO::getEmployeeId).toList();
            Map<Long, List<EmployeeSalesTargetDO>> targets = mapper.selectTargets(enterpriseId, query.getYear(), ids)
                    .stream().collect(Collectors.groupingBy(EmployeeSalesTargetDO::getEmployeeId));
            for (SalesTargetVO row : rows) {
                List<EmployeeSalesTargetDO> months = targets.getOrDefault(row.getEmployeeId(), List.of());
                row.setMonthList(converter.toMonths(months));
                if (!months.isEmpty()) {
                    EmployeeSalesTargetDO first = months.get(0);
                    row.setUpdateName(first.getUpdateName());
                    row.setUpdateTime(first.getUpdateTime());
                    row.setCreateTime(first.getCreateTime());
                }
            }
        }
        return page(query.getPageIndex(), query.getPageSize(), total, rows);
    }

    @Override
    public PageDTO<SalesReceiveVO> queryReceivables(Long enterpriseId, SalesReceiveQuery query) {
        requireEnterprise(enterpriseId);
        long offset = offset(query.getPageIndex(), query.getPageSize());
        SalesReceiveFilterDTO filter = normalize(query.getFilter());
        LocalDateTime[] bounds = bounds(filter);
        long total = mapper.countReceivables(enterpriseId, filter, bounds[0], bounds[1]);
        if (offset >= total) return page(query.getPageIndex(), query.getPageSize(), total, List.of());
        BigDecimal amount = mapper.sumReceivables(enterpriseId, filter, bounds[0], bounds[1]);
        List<SalesReceiveVO> rows = mapper.selectReceivables(enterpriseId, filter, bounds[0], bounds[1], offset, query.getPageSize());
        setRates(rows, amount);
        return page(query.getPageIndex(), query.getPageSize(), total, rows);
    }

    @Override
    public byte[] exportReceivables(Long enterpriseId, SalesReceiveFilterDTO requestedFilter) {
        requireEnterprise(enterpriseId);
        SalesReceiveFilterDTO filter = normalize(requestedFilter);
        LocalDateTime[] bounds = bounds(filter);
        List<SalesReceiveVO> rows = mapper.selectReceivables(enterpriseId, filter, bounds[0], bounds[1], null, null);
        BigDecimal total = rows.stream().map(SalesReceiveVO::getReceiveAmount).reduce(BigDecimal.ZERO, BigDecimal::add);
        setRates(rows, total);
        ByteArrayOutputStream output = new ByteArrayOutputStream();
        // 显式写入工作表，空结果也保留三列表头。
        FesodSheet.write(output, SalesReceiveExportRow.class).sheet("销售应收统计")
                .doWrite(converter.toExportRows(rows));
        return output.toByteArray();
    }

    private static void requireEnterprise(Long enterpriseId) {
        if (enterpriseId == null || enterpriseId <= 0) throw new IllegalArgumentException("缺少有效企业信息");
    }

    private static long offset(long index, long size) {
        if (index < 1 || size < 1) throw new IllegalArgumentException("页码和每页条数必须大于0");
        try {
            return Math.multiplyExact(index - 1, size);
        } catch (ArithmeticException e) {
            throw new IllegalArgumentException("分页范围过大", e);
        }
    }

    private static SalesReceiveFilterDTO normalize(SalesReceiveFilterDTO filter) {
        if (filter == null) filter = new SalesReceiveFilterDTO();
        if (filter.getEmployeeIdList() != null && filter.getEmployeeIdList().stream().anyMatch(id -> id == null || id <= 0)) {
            throw new IllegalArgumentException("员工ID必须大于0");
        }
        return filter;
    }

    private static LocalDateTime[] bounds(SalesReceiveFilterDTO filter) {
        YearMonth start = filter.getBusinessStartDate() == null ? null : YearMonth.from(filter.getBusinessStartDate());
        YearMonth end = filter.getBusinessEndDate() == null ? null : YearMonth.from(filter.getBusinessEndDate());
        if (start != null && end != null && start.isAfter(end)) throw new IllegalArgumentException("开始月份不能晚于结束月份");
        // 与参考项目按账单月份筛选一致；范围查询保留business_date索引可用性。
        if ((start != null && (start.getYear() < 1000 || start.getYear() > 9999))
                || (end != null && (end.getYear() < 1000 || end.getYear() >= 9999))) {
            throw new IllegalArgumentException("账单月份超出支持范围");
        }
        return new LocalDateTime[]{start == null ? null : start.atDay(1).atStartOfDay(),
                end == null ? null : end.plusMonths(1).atDay(1).atStartOfDay()};
    }

    private static void setRates(List<SalesReceiveVO> rows, BigDecimal total) {
        for (SalesReceiveVO row : rows) {
            row.setReceiveAmountRate(total == null || total.signum() == 0 ? BigDecimal.ZERO
                    : row.getReceiveAmount().divide(total, 4, RoundingMode.HALF_UP).multiply(BigDecimal.valueOf(100)));
        }
    }

    private static <T> PageDTO<T> page(long index, long size, long total, List<T> rows) {
        return new PageDTO<>(index, size, total, total / size + (total % size == 0 ? 0 : 1), rows);
    }
}
