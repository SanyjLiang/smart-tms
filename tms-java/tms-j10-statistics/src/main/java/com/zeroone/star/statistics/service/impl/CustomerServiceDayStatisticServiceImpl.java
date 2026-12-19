package com.zeroone.star.statistics.service.impl;

import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.statistics.CustomerServiceDayStatisticQuery;
import com.zeroone.star.project.vo.j10.statistics.CustomerServiceDayStatisticExportVO;
import com.zeroone.star.project.vo.j10.statistics.CustomerServiceDayStatisticVO;
import com.zeroone.star.statistics.mapper.CustomerServiceDayStatisticMapper;
import com.zeroone.star.statistics.result.EmployeeResult;
import com.zeroone.star.statistics.result.OrderStatisticResult;
import com.zeroone.star.statistics.result.PayOrderStatisticResult;
import com.zeroone.star.statistics.result.WaybillStatisticResult;
import com.zeroone.star.statistics.service.CustomerServiceDayStatisticService;
import com.zeroone.star.statistics.service.impl.mapper.CustomerServiceDayStatisticConvert;
import com.zeroone.star.statistics.utils.HttpUtils;
import jakarta.annotation.Resource;
import lombok.SneakyThrows;
import org.springframework.http.HttpHeaders;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Service;

import java.io.ByteArrayOutputStream;
import java.math.BigDecimal;
import java.math.RoundingMode;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.Collections;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.function.Function;
import java.util.stream.Collectors;

/**
 * <p>描述：客服日报统计 Service 实现（各人独立实现，放 service.impl 包）</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Service
public class CustomerServiceDayStatisticServiceImpl implements CustomerServiceDayStatisticService {

    /** 客服角色码，对应 t_role.role_code */
    private static final String CUSTOMER_ROLE_CODE = "customer_role";

    /** 当前登录企业ID，无登录上下文返回 null（SQL 不过滤企业，与 j10 其它统计接口一致） */
    private Long currentEnterpriseId() {
        UserDTO user = userHolder.getCurrentUser();
        return user == null || user.getEnterpriseId() == null ? null : user.getEnterpriseId();
    }

    /** 内存分页：客服日报需要先跨 4 张表汇总并追加合计行，汇总完成后统一切页 */
    private PageDTO<CustomerServiceDayStatisticVO> buildPage(
            List<CustomerServiceDayStatisticVO> all, long pageIndex, long pageSize) {
        long index = pageIndex < 1 ? 1 : pageIndex;
        long size = pageSize < 1 ? 10 : pageSize;
        int total = all.size();
        long pages = total == 0 ? 0 : (total + size - 1) / size;
        long from = Math.min((index - 1) * size, total);
        long to = Math.min(from + size, total);
        List<CustomerServiceDayStatisticVO> rows = from >= total
                ? Collections.emptyList()
                : all.subList((int) from, (int) to);
        return new PageDTO<>(index, size, (long) total, pages, rows);
    }    @Resource
    private CustomerServiceDayStatisticMapper mapper;

    @Resource
    private UserHolder userHolder;

    @Resource
    private ExcelComponent excelComponent;

    @Override
    public PageDTO<CustomerServiceDayStatisticVO> queryCustomerServiceDayStatistic(CustomerServiceDayStatisticQuery query) {
        return buildPage(queryCustomerServiceDayStatisticAll(query), query.getPageIndex(), query.getPageSize());
    }

    /** 查询全部匹配数据（不分页），供查询接口分页与导出复用 */
    private List<CustomerServiceDayStatisticVO> queryCustomerServiceDayStatisticAll(CustomerServiceDayStatisticQuery query) {
        Long enterpriseId = currentEnterpriseId();
        List<EmployeeResult> employees = mapper.selectCustomerEmployees(
                enterpriseId, CUSTOMER_ROLE_CODE, query.getCustomerServiceIdList(), query.getDepartmentId());
        if (employees == null || employees.isEmpty()) {
            return Collections.emptyList();
        }

        List<Long> employeeIds = employees.stream()
                .map(EmployeeResult::getEmployeeId).collect(Collectors.toList());

        LocalDate start = query.getStartDate();
        LocalDate nextDay = query.getEndDate().plusDays(1);

        // 本期统计
        Map<Long, OrderStatisticResult> orderMap = toMap(
                mapper.selectOrderStatistics(enterpriseId, start, nextDay, employeeIds),
                OrderStatisticResult::getCustomerServiceId);
        Map<Long, WaybillStatisticResult> waybillMap = toMap(
                mapper.selectWaybillStatistics(enterpriseId, start, nextDay, employeeIds),
                WaybillStatisticResult::getCustomerServiceId);
        Map<Long, PayOrderStatisticResult> payOrderMap = toMap(
                mapper.selectPayOrderStatistics(enterpriseId, start, nextDay, employeeIds),
                PayOrderStatisticResult::getCustomerServiceId);

        // 去年同期运单
        LocalDate lastYearStart = start.minusYears(1);
        LocalDate lastYearNextDay = nextDay.minusYears(1);
        Map<Long, WaybillStatisticResult> lastYearWaybillMap = toMap(
                mapper.selectWaybillStatistics(enterpriseId, lastYearStart, lastYearNextDay, employeeIds),
                WaybillStatisticResult::getCustomerServiceId);

        // 组装每个客服的 VO
        List<CustomerServiceDayStatisticVO> voList = new ArrayList<>();
        for (EmployeeResult employee : employees) {
            Long employeeId = employee.getEmployeeId();
            CustomerServiceDayStatisticVO vo = CustomerServiceDayStatisticConvert.INSTANCE.toVO(employee);

            OrderStatisticResult order = orderMap.get(employeeId);
            if (order != null) {
                CustomerServiceDayStatisticConvert.INSTANCE.updateOrder(order, vo);
                vo.setOrderCount(order.getOrderCount() == null ? 0
                        : order.getOrderCount() - (order.getCancelOrderCount() == null ? 0 : order.getCancelOrderCount()));
            } else {
                vo.setOrderCount(0);
                vo.setCancelOrderCount(0);
            }

            WaybillStatisticResult waybill = waybillMap.get(employeeId);
            if (waybill != null) {
                CustomerServiceDayStatisticConvert.INSTANCE.updateWaybill(waybill, vo);
            } else {
                vo.setWaybillCount(0);
                vo.setTotalReceiveAmount(BigDecimal.ZERO);
                vo.setTotalPayableAmount(BigDecimal.ZERO);
                vo.setEnterpriseName("");
            }

            PayOrderStatisticResult payOrder = payOrderMap.get(employeeId);
            if (payOrder != null) {
                CustomerServiceDayStatisticConvert.INSTANCE.updatePayOrder(payOrder, vo);
            } else {
                vo.setPayOrderCount(0);
                vo.setPayableAmount(BigDecimal.ZERO);
            }

            WaybillStatisticResult lastYear = lastYearWaybillMap.get(employeeId);
            if (lastYear != null && lastYear.getWaybillCount() != null) {
                vo.setLastYearWaybillCount(lastYear.getWaybillCount());
                vo.setLastYearWaybillAmount(lastYear.getReceiveAmount() == null
                        ? BigDecimal.ZERO : lastYear.getReceiveAmount());
            } else {
                vo.setLastYearWaybillCount(0);
                vo.setLastYearWaybillAmount(BigDecimal.ZERO);
            }

            vo.setRate(calcRate(vo.getWaybillCount(), vo.getLastYearWaybillCount()));
            setDefaultAmounts(vo);
            voList.add(vo);
        }

        // 按部门追加合计行
        return appendDepartmentSummary(voList, employees);
    }

    @Override
    @SneakyThrows
    public ResponseEntity<byte[]> exportCustomerServiceDayStatistic(CustomerServiceDayStatisticQuery query) {
        List<CustomerServiceDayStatisticVO> voList = queryCustomerServiceDayStatisticAll(query);
        List<CustomerServiceDayStatisticExportVO> exportList =
                CustomerServiceDayStatisticConvert.INSTANCE.toExportVOList(voList);
        for (int i = 0; i < exportList.size(); i++) {
            exportList.get(i).setSerialNo(String.valueOf(i + 1));
        }

        //1.获取输出流
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        excelComponent.export("客服日报表", out, CustomerServiceDayStatisticExportVO.class, exportList);
        byte[] excelData = out.toByteArray();
        //2.构建响应头
        HttpHeaders headers = HttpUtils.createHttpHeaders("客服日报表.xlsx");
        return new ResponseEntity<>(excelData, headers, HttpStatus.OK);
    }

    /** 列表转 Map（按 key 分组，key 为空过滤） */
    private <T> Map<Long, T> toMap(List<T> list, Function<T, Long> keyGetter) {
        if (list == null || list.isEmpty()) {
            return Collections.emptyMap();
        }
        return list.stream()
                .filter(Objects::nonNull)
                .filter(e -> keyGetter.apply(e) != null)
                .collect(Collectors.toMap(keyGetter, Function.identity(), (a, b) -> a, LinkedHashMap::new));
    }

    /** 同比增长率 = (本期运单量 - 去年同期) / 本期运单量 × 100，保留2位 */
    private BigDecimal calcRate(Integer current, Integer lastYear) {
        int cur = current == null ? 0 : current;
        int last = lastYear == null ? 0 : lastYear;
        if (cur == 0) {
            return BigDecimal.ZERO;
        }
        return BigDecimal.valueOf(cur - last)
                .multiply(BigDecimal.valueOf(100))
                .divide(BigDecimal.valueOf(cur), 2, RoundingMode.HALF_UP);
    }

    /** 金额字段null兜底 */
    private void setDefaultAmounts(CustomerServiceDayStatisticVO vo) {
        if (vo.getOrderCount() == null) {
            vo.setOrderCount(0);
        }
        if (vo.getCancelOrderCount() == null) {
            vo.setCancelOrderCount(0);
        }
        if (vo.getWaybillCount() == null) {
            vo.setWaybillCount(0);
        }
        if (vo.getPayOrderCount() == null) {
            vo.setPayOrderCount(0);
        }
        if (vo.getLastYearWaybillCount() == null) {
            vo.setLastYearWaybillCount(0);
        }
        if (vo.getTotalReceiveAmount() == null) {
            vo.setTotalReceiveAmount(BigDecimal.ZERO);
        }
        if (vo.getTotalPayableAmount() == null) {
            vo.setTotalPayableAmount(BigDecimal.ZERO);
        }
        if (vo.getPayableAmount() == null) {
            vo.setPayableAmount(BigDecimal.ZERO);
        }
        if (vo.getLastYearWaybillAmount() == null) {
            vo.setLastYearWaybillAmount(BigDecimal.ZERO);
        }
    }

    /** 按部门分组，每组末尾追加一条“部门负责人_合计”行 */
    private List<CustomerServiceDayStatisticVO> appendDepartmentSummary(
            List<CustomerServiceDayStatisticVO> voList, List<EmployeeResult> employees) {
        if (voList.isEmpty()) {
            return voList;
        }
        Map<Long, String> managerNameMap = new LinkedHashMap<>();
        Map<Long, String> departmentNameMap = new LinkedHashMap<>();
        for (EmployeeResult e : employees) {
            if (e.getDepartmentId() != null) {
                departmentNameMap.putIfAbsent(e.getDepartmentId(), e.getDepartmentName());
                managerNameMap.putIfAbsent(e.getDepartmentId(), e.getManagerName());
            }
        }

        Map<Long, List<CustomerServiceDayStatisticVO>> groupByDept = voList.stream()
                .collect(Collectors.groupingBy(
                        vo -> vo.getDepartmentId() == null ? -1L : vo.getDepartmentId(),
                        LinkedHashMap::new, Collectors.toList()));

        List<CustomerServiceDayStatisticVO> result = new ArrayList<>();
        for (Map.Entry<Long, List<CustomerServiceDayStatisticVO>> entry : groupByDept.entrySet()) {
            Long deptId = entry.getKey();
            List<CustomerServiceDayStatisticVO> group = entry.getValue();
            result.addAll(group);

            CustomerServiceDayStatisticVO sum = new CustomerServiceDayStatisticVO();
            String manager = managerNameMap.getOrDefault(deptId, "");
            sum.setEmployeeName((manager == null ? "" : manager) + "_合计");
            sum.setDepartmentId(deptId == -1L ? null : deptId);
            sum.setDepartmentName(departmentNameMap.get(deptId));
            sum.setEnterpriseName(joinEnterpriseNames(group));

            sum.setOrderCount(group.stream().mapToInt(CustomerServiceDayStatisticVO::getOrderCount).sum());
            sum.setCancelOrderCount(group.stream().mapToInt(CustomerServiceDayStatisticVO::getCancelOrderCount).sum());
            sum.setWaybillCount(group.stream().mapToInt(CustomerServiceDayStatisticVO::getWaybillCount).sum());
            sum.setPayOrderCount(group.stream().mapToInt(CustomerServiceDayStatisticVO::getPayOrderCount).sum());
            sum.setLastYearWaybillCount(group.stream().mapToInt(CustomerServiceDayStatisticVO::getLastYearWaybillCount).sum());
            sum.setTotalReceiveAmount(sumAmount(group, CustomerServiceDayStatisticVO::getTotalReceiveAmount));
            sum.setTotalPayableAmount(sumAmount(group, CustomerServiceDayStatisticVO::getTotalPayableAmount));
            sum.setPayableAmount(sumAmount(group, CustomerServiceDayStatisticVO::getPayableAmount));
            sum.setLastYearWaybillAmount(sumAmount(group, CustomerServiceDayStatisticVO::getLastYearWaybillAmount));
            sum.setRate(calcRate(sum.getWaybillCount(), sum.getLastYearWaybillCount()));
            result.add(sum);
        }
        return result;
    }

    /** 汇总金额 */
    private BigDecimal sumAmount(List<CustomerServiceDayStatisticVO> list,
                                 Function<CustomerServiceDayStatisticVO, BigDecimal> getter) {
        return list.stream().map(getter).filter(Objects::nonNull)
                .reduce(BigDecimal.ZERO, BigDecimal::add);
    }

    /** 拼接企业名（去重，逗号分隔） */
    private String joinEnterpriseNames(List<CustomerServiceDayStatisticVO> list) {
        return list.stream()
                .map(CustomerServiceDayStatisticVO::getEnterpriseName)
                .filter(name -> name != null && !name.isEmpty())
                .flatMap(name -> java.util.Arrays.stream(name.split(",")))
                .distinct()
                .collect(Collectors.joining(","));
    }
}
