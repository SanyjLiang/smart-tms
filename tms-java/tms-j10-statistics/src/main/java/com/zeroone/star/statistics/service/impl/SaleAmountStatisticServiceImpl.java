package com.zeroone.star.statistics.service.impl;

import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.sale.EmployeeDTO;
import com.zeroone.star.project.dto.j10.sale.SaleAmountAggregateDTO;
import com.zeroone.star.project.query.j10.sale.SaleAmountQuery;
import com.zeroone.star.project.vo.j10.sale.SaleAmountStatisticVO;
import com.zeroone.star.statistics.constant.SaleReportConstant;
import com.zeroone.star.statistics.enums.WaybillStatusEnum;
import com.zeroone.star.statistics.mapper.SaleAmountStatisticMapper;
import com.zeroone.star.statistics.service.SaleAmountStatisticService;
import com.zeroone.star.statistics.utils.BigDecimalUtil;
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
import java.math.RoundingMode;
import java.util.ArrayList;
import java.util.Collection;
import java.util.Collections;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.function.Function;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：销售收入成本明细表业务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Service
public class SaleAmountStatisticServiceImpl implements SaleAmountStatisticService {

    @Resource
    private SaleAmountStatisticMapper mapper;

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
     * 内存分页：收入成本明细需先跨运单、订单、费用表汇总，汇总完成后统一切页
     */
    private PageDTO<SaleAmountStatisticVO> buildPage(
            List<SaleAmountStatisticVO> all, long pageIndex, long pageSize) {
        long index = pageIndex < 1 ? 1 : pageIndex;
        long size = pageSize < 1 ? 10 : pageSize;
        int total = all.size();
        long pages = total == 0 ? 0 : (total + size - 1) / size;
        long from = Math.min((index - 1) * size, total);
        long to = Math.min(from + size, total);
        List<SaleAmountStatisticVO> rows = from >= total
                ? Collections.emptyList()
                : all.subList((int) from, (int) to);
        return new PageDTO<>(index, size, (long) total, pages, rows);
    }

    @Override
    public PageDTO<SaleAmountStatisticVO> querySaleAmountStatisticList(SaleAmountQuery query) {
        return buildPage(queryAll(query), query.getPageIndex(), query.getPageSize());
    }

    @Override
    @SneakyThrows
    public ResponseEntity<byte[]> exportSaleAmountStatisticList(SaleAmountQuery query) {
        if (query.getQueryDate() == null) {
            throw new IllegalArgumentException("请选择月份");
        }
        List<SaleAmountStatisticVO> rows = queryAll(query);
        //1.获取输出流
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        excelComponent.export(SaleReportConstant.SALE_AMOUNT_FILE_NAME, out, SaleAmountStatisticVO.class, rows);
        byte[] excelData = out.toByteArray();
        //2.关闭资源
        out.close();
        //3.构建响应头
        HttpHeaders headers = HttpUtils.createHttpHeaders(SaleReportConstant.SALE_AMOUNT_FILE_NAME + ".xlsx");
        return new ResponseEntity<>(excelData, headers, HttpStatus.OK);
    }

    /**
     * 查询全部匹配数据（不分页），供查询接口分页与导出复用
     */
    private List<SaleAmountStatisticVO> queryAll(SaleAmountQuery query) {
        if (query == null || query.getQueryDate() == null) {
            return Collections.emptyList();
        }

        Collection<Long> filterEmployeeIds = query.getEmployeeId() == null
                ? Collections.emptyList()
                : Collections.singletonList(query.getEmployeeId());
        Long enterpriseId = resolveEnterpriseId(query.getEnterpriseId());
        List<EmployeeDTO> employees = loadSalesEmployees(
                enterpriseId, query.getDepartmentId(), filterEmployeeIds);
        if (employees.isEmpty()) {
            return Collections.emptyList();
        }

        List<Long> employeeIds = employees.stream().map(EmployeeDTO::getEmployeeId).toList();
        Map<Long, SaleAmountAggregateDTO> aggregateMap = mapper.selectSaleAmountAggregate(
                        employeeIds, query.getQueryDate(), WaybillStatusEnum.CANCEL.getValue())
                .stream()
                .filter(item -> item.getEmployeeId() != null)
                .collect(Collectors.toMap(SaleAmountAggregateDTO::getEmployeeId, Function.identity(), (left, right) -> left));

        List<SaleAmountStatisticVO> result = new ArrayList<>(employees.size());
        for (EmployeeDTO employee : employees) {
            SaleAmountAggregateDTO aggregate = aggregateMap.get(employee.getEmployeeId());
            BigDecimal receiveAmount = value(aggregate, SaleAmountAggregateDTO::getReceiveAmount);
            BigDecimal payableAmount = value(aggregate, SaleAmountAggregateDTO::getPayableAmount);
            BigDecimal expenseAmount = value(aggregate, SaleAmountAggregateDTO::getExpenseAmount);
            BigDecimal taxAmount = value(aggregate, SaleAmountAggregateDTO::getTaxAmount);

            BigDecimal profitAmount = receiveAmount
                    .subtract(payableAmount)
                    .subtract(taxAmount)
                    .setScale(SaleReportConstant.AMOUNT_SCALE, RoundingMode.HALF_UP);
            BigDecimal profitRate = receiveAmount.compareTo(BigDecimal.ZERO) > 0
                    ? profitAmount.multiply(BigDecimal.valueOf(100))
                    .divide(receiveAmount, SaleReportConstant.RATE_SCALE, RoundingMode.HALF_UP)
                    : BigDecimal.ZERO;

            SaleAmountStatisticVO row = new SaleAmountStatisticVO();
            row.setEmployeeId(employee.getEmployeeId());
            row.setEmployeeName(employee.getEmployeeName());
            row.setReceiveAmount(receiveAmount);
            row.setPayableAmount(payableAmount);
            row.setExpenseAmount(expenseAmount);
            row.setSalaryAmount(value(aggregate, SaleAmountAggregateDTO::getSalaryAmount));
            row.setCarCostAmount(value(aggregate, SaleAmountAggregateDTO::getCarCostAmount));
            row.setTaxAmount(taxAmount);
            row.setProfitAmount(profitAmount);
            row.setProfitRate(profitRate);
            result.add(row);
        }
        return result;
    }

    /**
     * 查询销售角色员工，并按员工ID过滤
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

    private BigDecimal value(SaleAmountAggregateDTO aggregate,
                             Function<SaleAmountAggregateDTO, BigDecimal> getter) {
        return aggregate == null ? BigDecimal.ZERO : BigDecimalUtil.zeroIfNull(getter.apply(aggregate));
    }
}
