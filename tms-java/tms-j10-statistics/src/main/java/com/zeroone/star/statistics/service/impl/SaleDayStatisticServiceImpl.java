package com.zeroone.star.statistics.service.impl;

import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.sale.DepartmentManagerDTO;
import com.zeroone.star.project.dto.j10.sale.EmployeeAmountDTO;
import com.zeroone.star.project.dto.j10.sale.EmployeeDTO;
import com.zeroone.star.project.dto.j10.sale.SaleDayAggregateDTO;
import com.zeroone.star.project.query.j10.sale.SaleDayStatisticQuery;
import com.zeroone.star.project.vo.j10.sale.SaleDayStatisticVO;
import com.zeroone.star.statistics.constant.SaleReportConstant;
import com.zeroone.star.statistics.enums.WaybillStatusEnum;
import com.zeroone.star.statistics.mapper.SaleDayStatisticMapper;
import com.zeroone.star.statistics.service.SaleDayStatisticService;
import com.zeroone.star.statistics.utils.BigDecimalUtil;
import com.zeroone.star.statistics.utils.DateRangeUtil;
import com.zeroone.star.statistics.utils.HttpUtils;
import jakarta.annotation.Resource;
import lombok.SneakyThrows;
import org.springframework.http.HttpHeaders;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.io.ByteArrayOutputStream;
import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.Collection;
import java.util.Collections;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.function.Function;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：销售日报统计业务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Service
public class SaleDayStatisticServiceImpl implements SaleDayStatisticService {

    @Resource
    private SaleDayStatisticMapper mapper;

    @Resource
    private UserHolder userHolder;

    @Resource
    private ExcelComponent excelComponent;

    /**
     * 企业范围：登录上下文优先，没有登录信息时回退到请求参数
     */
    private Long resolveEnterpriseId(Long paramEnterpriseId) {
        UserDTO user = userHolder.getCurrentUser();
        if (user != null && user.getEnterpriseId() != null && user.getEnterpriseId() > 0) {
            return user.getEnterpriseId();
        }
        return paramEnterpriseId;
    }

    /**
     * 内存分页：销售日报需先按部门汇总并追加合计行，汇总完成后统一切页
     */
    private PageDTO<SaleDayStatisticVO> buildPage(
            List<SaleDayStatisticVO> all, long pageIndex, long pageSize) {
        long index = pageIndex < 1 ? 1 : pageIndex;
        long size = pageSize < 1 ? 10 : pageSize;
        int total = all.size();
        long pages = total == 0 ? 0 : (total + size - 1) / size;
        long from = Math.min((index - 1) * size, total);
        long to = Math.min(from + size, total);
        List<SaleDayStatisticVO> rows = from >= total
                ? Collections.emptyList()
                : all.subList((int) from, (int) to);
        return new PageDTO<>(index, size, (long) total, pages, rows);
    }

    @Override
    public PageDTO<SaleDayStatisticVO> querySaleDayStatisticList(SaleDayStatisticQuery query) {
        return buildPage(queryAll(query), query.getPageIndex(), query.getPageSize());
    }

    @Override
    @SneakyThrows
    public ResponseEntity<byte[]> exportSaleDayStatisticList(SaleDayStatisticQuery query) {
        DateRangeUtil.checkOneMonth(query.getStartDate(), query.getEndDate());
        List<SaleDayStatisticVO> rows = queryAll(query);
        int serialNo = 1;
        for (SaleDayStatisticVO row : rows) {
            if (row.getEmployeeName() != null
                    && row.getEmployeeName().endsWith(SaleReportConstant.DEPARTMENT_TOTAL_SUFFIX)) {
                row.setSerialNo(SaleReportConstant.DEPARTMENT_TOTAL_SERIAL_NO);
                serialNo = 1;
            } else {
                row.setSerialNo(String.valueOf(serialNo++));
            }
        }
        //1.获取输出流
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        excelComponent.export(SaleReportConstant.SALE_DAY_FILE_NAME, out, SaleDayStatisticVO.class, rows);
        byte[] excelData = out.toByteArray();
        //2.关闭资源
        out.close();
        //3.构建响应头
        HttpHeaders headers = HttpUtils.createHttpHeaders(SaleReportConstant.SALE_DAY_FILE_NAME + ".xlsx");
        return new ResponseEntity<>(excelData, headers, HttpStatus.OK);
    }

    /**
     * 查询全部匹配数据（不分页），供查询接口分页与导出复用
     */
    private List<SaleDayStatisticVO> queryAll(SaleDayStatisticQuery query) {
        if (query == null || query.getStartDate() == null || query.getEndDate() == null) {
            return Collections.emptyList();
        }

        Long enterpriseId = resolveEnterpriseId(query.getEnterpriseId());
        List<EmployeeDTO> employees = loadSalesEmployees(
                enterpriseId, query.getDepartmentId(), query.getSalesIdList());
        if (employees.isEmpty()) {
            return Collections.emptyList();
        }

        LocalDate startDate = query.getStartDate();
        LocalDate endDate = query.getEndDate();
        LocalDate lastYearStartDate = DateRangeUtil.minusOneYear(startDate);
        LocalDate lastYearEndDate = DateRangeUtil.minusOneYear(endDate);

        List<Long> employeeIds = employees.stream().map(EmployeeDTO::getEmployeeId).toList();
        Map<Long, BigDecimal> targetMap = toAmountMap(
                mapper.sumTargetByEmployee(employeeIds, startDate, endDate));
        Map<Long, BigDecimal> lastYearTargetMap = toAmountMap(
                mapper.sumTargetByEmployee(employeeIds, lastYearStartDate, lastYearEndDate));

        Integer excludeStatus = WaybillStatusEnum.CANCEL.getValue();
        Map<Long, SaleDayAggregateDTO> aggregateMap = toSaleDayAggregateMap(
                mapper.selectSaleDayAggregate(employeeIds, startDate, endDate, excludeStatus));
        Map<Long, SaleDayAggregateDTO> lastYearAggregateMap = toSaleDayAggregateMap(
                mapper.selectSaleDayAggregate(employeeIds, lastYearStartDate, lastYearEndDate, excludeStatus));

        List<SaleDayStatisticVO> employeeRows = new ArrayList<>(employees.size());
        for (EmployeeDTO employee : employees) {
            Long employeeId = employee.getEmployeeId();
            SaleDayAggregateDTO aggregate = aggregateMap.get(employeeId);
            SaleDayAggregateDTO lastYearAggregate = lastYearAggregateMap.get(employeeId);

            BigDecimal targetAmount = BigDecimalUtil.zeroIfNull(targetMap.get(employeeId));
            BigDecimal completedAmount = value(aggregate, SaleDayAggregateDTO::getReceiveAmount);
            BigDecimal lastYearTargetAmount = BigDecimalUtil.zeroIfNull(lastYearTargetMap.get(employeeId));
            BigDecimal lastYearCompletedAmount = value(lastYearAggregate, SaleDayAggregateDTO::getReceiveAmount);

            SaleDayStatisticVO row = new SaleDayStatisticVO();
            row.setEmployeeId(employeeId);
            row.setEmployeeName(employee.getEmployeeName());
            row.setDepartmentId(employee.getDepartmentId());
            row.setDepartmentName(employee.getDepartmentName());
            row.setTargetAmount(targetAmount);
            row.setCompletedAmount(completedAmount);
            row.setInCompleteAmount(targetAmount.compareTo(completedAmount) < 0
                    ? BigDecimal.ZERO
                    : BigDecimalUtil.subtract(targetAmount, completedAmount, SaleReportConstant.DETAIL_SCALE));
            row.setCompleteRate(BigDecimalUtil.dividePercent(completedAmount, targetAmount));
            row.setLastYearTargetAmount(lastYearTargetAmount);
            row.setLastYearCompletedAmount(lastYearCompletedAmount);
            row.setRate(BigDecimalUtil.dividePercent(
                    BigDecimalUtil.subtract(completedAmount, lastYearCompletedAmount, SaleReportConstant.DETAIL_SCALE),
                    lastYearCompletedAmount));
            row.setWaybillCount(count(aggregate, SaleDayAggregateDTO::getWaybillCount));
            row.setReceiveAmount(completedAmount);
            row.setFreightAmount(value(aggregate, SaleDayAggregateDTO::getFreightAmount));
            row.setOilCardAmount(value(aggregate, SaleDayAggregateDTO::getOilCardAmount));
            row.setExceptionAmount(value(aggregate, SaleDayAggregateDTO::getExceptionAmount));
            row.setSalaryAmount(value(aggregate, SaleDayAggregateDTO::getSalaryAmount));
            row.setCarCostAmount(value(aggregate, SaleDayAggregateDTO::getCarCostAmount));
            BigDecimal profitAmount = value(aggregate, SaleDayAggregateDTO::getProfitAmount);
            row.setProfitAmount(profitAmount);
            row.setProfitRate(BigDecimalUtil.dividePercent(profitAmount, completedAmount));
            employeeRows.add(row);
        }

        return buildDepartmentResult(employeeRows);
    }

    /**
     * 按部门组装员工行与部门合计行
     *
     * @param employeeRows 员工行数据
     * @return 含部门合计行的数据
     */
    private List<SaleDayStatisticVO> buildDepartmentResult(List<SaleDayStatisticVO> employeeRows) {
        Map<Long, List<SaleDayStatisticVO>> departmentRows = new LinkedHashMap<>();
        for (SaleDayStatisticVO row : employeeRows) {
            Long departmentId = row.getDepartmentId() == null ? 0L : row.getDepartmentId();
            departmentRows.computeIfAbsent(departmentId, key -> new ArrayList<>()).add(row);
        }
        if (departmentRows.isEmpty()) {
            return Collections.emptyList();
        }

        Map<Long, DepartmentManagerDTO> managerMap = mapper.selectManagers(departmentRows.keySet())
                .stream()
                .filter(item -> item.getDepartmentId() != null)
                .collect(Collectors.toMap(DepartmentManagerDTO::getDepartmentId, Function.identity(), (left, right) -> left));

        List<SaleDayStatisticVO> result = new ArrayList<>(employeeRows.size() + departmentRows.size());
        for (Map.Entry<Long, List<SaleDayStatisticVO>> entry : departmentRows.entrySet()) {
            List<SaleDayStatisticVO> rows = entry.getValue();
            result.addAll(rows);

            DepartmentManagerDTO manager = managerMap.get(entry.getKey());
            SaleDayStatisticVO total = new SaleDayStatisticVO();
            total.setEmployeeId(manager == null ? null : manager.getManagerId());
            total.setEmployeeName((manager == null || manager.getManagerName() == null ? "" : manager.getManagerName())
                    + SaleReportConstant.DEPARTMENT_TOTAL_SUFFIX);
            total.setDepartmentId(entry.getKey());
            total.setDepartmentName(rows.get(0).getDepartmentName());

            BigDecimal targetAmount = rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getTargetAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add);
            BigDecimal completedAmount = rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getCompletedAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add);
            BigDecimal lastYearCompletedAmount = rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getLastYearCompletedAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add);
            BigDecimal receiveAmount = rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getReceiveAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add);
            BigDecimal profitAmount = rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getProfitAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add);

            total.setTargetAmount(targetAmount);
            total.setCompletedAmount(completedAmount);
            total.setInCompleteAmount(targetAmount.compareTo(completedAmount) < 0
                    ? BigDecimal.ZERO
                    : BigDecimalUtil.subtract(targetAmount, completedAmount, SaleReportConstant.DETAIL_SCALE));
            total.setCompleteRate(BigDecimalUtil.dividePercent(completedAmount, targetAmount));
            total.setLastYearTargetAmount(rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getLastYearTargetAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add));
            total.setLastYearCompletedAmount(lastYearCompletedAmount);
            total.setRate(BigDecimalUtil.dividePercent(
                    BigDecimalUtil.subtract(completedAmount, lastYearCompletedAmount, SaleReportConstant.DETAIL_SCALE),
                    lastYearCompletedAmount));
            total.setWaybillCount(rows.stream()
                    .mapToInt(row -> row.getWaybillCount() == null ? 0 : row.getWaybillCount())
                    .sum());
            total.setReceiveAmount(receiveAmount);
            total.setFreightAmount(rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getFreightAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add));
            total.setOilCardAmount(rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getOilCardAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add));
            total.setExceptionAmount(rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getExceptionAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add));
            total.setSalaryAmount(rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getSalaryAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add));
            total.setCarCostAmount(rows.stream()
                    .map(row -> BigDecimalUtil.zeroIfNull(row.getCarCostAmount()))
                    .reduce(BigDecimal.ZERO, BigDecimal::add));
            total.setProfitAmount(profitAmount);
            total.setProfitRate(BigDecimalUtil.dividePercent(profitAmount, receiveAmount));
            result.add(total);
        }
        return result;
    }

    /**
     * 查询销售角色员工，并按前端传入的销售ID过滤
     */
    private List<EmployeeDTO> loadSalesEmployees(Long enterpriseId,
                                                 Long departmentId,
                                                 Collection<Long> filterEmployeeIds) {
        String roleCode = mapper.selectSystemConfigValue(SaleReportConstant.SALES_ROLE_CODE_CONFIG_KEY);
        if (!StringUtils.hasText(roleCode)) {
            roleCode = SaleReportConstant.DEFAULT_SALES_ROLE_CODE;
        }
        List<EmployeeDTO> employees = mapper.selectSalesEmployees(enterpriseId, roleCode, departmentId);
        if (filterEmployeeIds == null || filterEmployeeIds.isEmpty()) {
            return employees;
        }
        Set<Long> allEmployeeIds = employees.stream()
                .map(EmployeeDTO::getEmployeeId)
                .collect(Collectors.toSet());
        if (!allEmployeeIds.containsAll(filterEmployeeIds)) {
            return Collections.emptyList();
        }
        return employees.stream()
                .filter(employee -> filterEmployeeIds.contains(employee.getEmployeeId()))
                .toList();
    }

    private Map<Long, BigDecimal> toAmountMap(List<EmployeeAmountDTO> amountList) {
        return amountList.stream()
                .filter(item -> item.getEmployeeId() != null)
                .collect(Collectors.toMap(EmployeeAmountDTO::getEmployeeId,
                        item -> BigDecimalUtil.zeroIfNull(item.getAmount()), (left, right) -> left));
    }

    private Map<Long, SaleDayAggregateDTO> toSaleDayAggregateMap(List<SaleDayAggregateDTO> aggregateList) {
        return aggregateList.stream()
                .filter(item -> item.getEmployeeId() != null)
                .collect(Collectors.toMap(SaleDayAggregateDTO::getEmployeeId, Function.identity(), (left, right) -> left));
    }

    private BigDecimal value(SaleDayAggregateDTO aggregate,
                             Function<SaleDayAggregateDTO, BigDecimal> getter) {
        return aggregate == null ? BigDecimal.ZERO : BigDecimalUtil.zeroIfNull(getter.apply(aggregate));
    }

    private Integer count(SaleDayAggregateDTO aggregate,
                          Function<SaleDayAggregateDTO, Integer> getter) {
        if (aggregate == null) {
            return 0;
        }
        Integer value = getter.apply(aggregate);
        return value == null ? 0 : value;
    }
}
