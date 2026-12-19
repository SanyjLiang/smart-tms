package com.zeroone.star.j8.transitcost.service.impl;

import com.zeroone.star.j8.transitcost.mapper.CarCostBasicInfoMapper;
import com.zeroone.star.j8.transitcost.service.IWeeklyCostService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j8.transitcost.WeeklyCostQuery;
import com.zeroone.star.project.vo.j8.transitcost.WeeklyCostDetailVO;
import com.zeroone.star.project.vo.j8.transitcost.WeeklyCostVO;
import org.springframework.stereotype.Service;

import jakarta.annotation.Resource;
import java.math.BigDecimal;
import java.math.RoundingMode;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.Map;
import java.util.function.Function;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：费用周报业务实现（多来源 Java 合并，参考 CarCostReportNewService）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Violet Evergarden
 * @since 2026-11-25
 */
@Service
public class WeeklyCostServiceImpl implements IWeeklyCostService {

    @Resource
    private CarCostBasicInfoMapper carCostBasicInfoMapper;

    @Override
    public List<WeeklyCostDetailVO> queryDetail(WeeklyCostQuery query) {
        // 1. 车辆范围：指定车辆，或全部自有车（business_mode = 0）
        List<Long> vehicleIds = new ArrayList<>();
        if (query.getVehicleId() != null) {
            vehicleIds.add(query.getVehicleId());
        } else {
            vehicleIds = carCostBasicInfoMapper.selectSelfVehicleIds();
        }
        if (vehicleIds.isEmpty()) {
            return new ArrayList<>();
        }

        // 2. 运单行（明细主行：每运单一条，含应收/费用日期）
        List<WeeklyCostDetailVO> rows = carCostBasicInfoMapper.selectWaybillRows(
                vehicleIds, query.getStartDate(), query.getEndDate());
        if (rows.isEmpty()) {
            return rows;
        }
        List<Long> waybillIds = rows.stream()
                .map(WeeklyCostDetailVO::getWaybillId)
                .collect(Collectors.toList());

        // 3. 补充里程/油耗/工资（basic_info，每运单一条）
        Map<Long, WeeklyCostDetailVO> basicInfoMap = carCostBasicInfoMapper.selectBasicInfoRows(waybillIds)
                .stream()
                .collect(Collectors.toMap(WeeklyCostDetailVO::getWaybillId, Function.identity(), (a, b) -> a));
        for (WeeklyCostDetailVO row : rows) {
            WeeklyCostDetailVO basic = basicInfoMap.get(row.getWaybillId());
            if (basic != null) {
                row.setHighSpeedMileage(nvl(basic.getHighSpeedMileage()));
                row.setLowSpeedMileage(nvl(basic.getLowSpeedMileage()));
                row.setTotalMileage(nvl(basic.getTotalMileage()));
                row.setOilConsumption(nvl(basic.getOilConsumption()));
                row.setSalaryAmount(nvl(basic.getSalaryAmount()));
            }
        }

        // 4. 补充四类运单费用（现金/专卡油/普卡油/ETC/尿素，仅审核通过）
        fillAmount(rows, carCostBasicInfoMapper.sumCashPayByWaybillIds(waybillIds),
                WeeklyCostDetailVO::getCashAmount, WeeklyCostDetailVO::setCashAmount);
        fillAmount(rows, carCostBasicInfoMapper.sumSpecialOilByWaybillIds(waybillIds),
                WeeklyCostDetailVO::getSpecialCardOilAmount, WeeklyCostDetailVO::setSpecialCardOilAmount);
        fillAmount(rows, carCostBasicInfoMapper.sumOrdinaryOilByWaybillIds(waybillIds),
                WeeklyCostDetailVO::getOrdinaryCardOilAmount, WeeklyCostDetailVO::setOrdinaryCardOilAmount);
        fillAmount(rows, carCostBasicInfoMapper.sumEtcByWaybillIds(waybillIds),
                WeeklyCostDetailVO::getEtcAmount, WeeklyCostDetailVO::setEtcAmount);
        fillAmount(rows, carCostBasicInfoMapper.sumUreaByWaybillIds(waybillIds),
                WeeklyCostDetailVO::getUreaAmount, WeeklyCostDetailVO::setUreaAmount);

        // 5. 运单行计算：支出 = 工资+现金+专卡油+普卡油+ETC+尿素；利润 = 应收 − 支出（月报口径）
        for (WeeklyCostDetailVO row : rows) {
            BigDecimal expense = nvl(row.getSalaryAmount())
                    .add(nvl(row.getCashAmount()))
                    .add(nvl(row.getSpecialCardOilAmount()))
                    .add(nvl(row.getOrdinaryCardOilAmount()))
                    .add(nvl(row.getEtcAmount()))
                    .add(nvl(row.getUreaAmount()));
            row.setExpenseAmount(expense);
            row.setProfitAmount(nvl(row.getReceiveAmount()).subtract(expense));
        }

        // 6. 追加车辆维度费用行（维修/保养/保险/审车，每费用单一条）
        List<WeeklyCostDetailVO> repairRows = carCostBasicInfoMapper.selectRepairRows(
                vehicleIds, query.getStartDate(), query.getEndDate());
        List<WeeklyCostDetailVO> maintenanceRows = carCostBasicInfoMapper.selectMaintenanceRows(
                vehicleIds, query.getStartDate(), query.getEndDate());
        List<WeeklyCostDetailVO> insuranceRows = carCostBasicInfoMapper.selectInsuranceRows(
                vehicleIds, query.getStartDate(), query.getEndDate());
        List<WeeklyCostDetailVO> reviewRows = carCostBasicInfoMapper.selectReviewRows(
                vehicleIds, query.getStartDate(), query.getEndDate());

        List<WeeklyCostDetailVO> result = new ArrayList<>(rows);
        result.addAll(repairRows);
        result.addAll(maintenanceRows);
        result.addAll(insuranceRows);
        result.addAll(reviewRows);

        // 7. 按费用日期排序
        result.sort(Comparator.comparing(WeeklyCostDetailVO::getCostDate,
                Comparator.nullsLast(Comparator.naturalOrder())));
        return result;
    }

    @Override
    public PageDTO<WeeklyCostVO> queryPage(WeeklyCostQuery query) {
        return pageResult(buildWeeklyCostList(query), query);
    }

    @Override
    public List<WeeklyCostVO> queryAll(WeeklyCostQuery query) {
        return buildWeeklyCostList(query);
    }

    /**
     * 按车辆聚合组装周报数据（queryPage / queryAll 共用）
     */
    private List<WeeklyCostVO> buildWeeklyCostList(WeeklyCostQuery query) {
        // 1. 车辆范围：自有车（vehicleId 不为空时按该车过滤）
        List<WeeklyCostDetailVO> vehicles = carCostBasicInfoMapper.selectSelfVehicleList();
        if (query.getVehicleId() != null) {
            vehicles = vehicles.stream()
                    .filter(v -> query.getVehicleId().equals(v.getVehicleId()))
                    .collect(Collectors.toList());
        }
        if (vehicles.isEmpty()) {
            return new ArrayList<>();
        }
        List<Long> vehicleIds = vehicles.stream()
                .map(WeeklyCostDetailVO::getVehicleId)
                .collect(Collectors.toList());

        // 2. 各来源按车辆聚合（结果以 WeeklyCostDetailVO 为中间载体）
        Map<Long, WeeklyCostDetailVO> basicMap = toMap(carCostBasicInfoMapper.sumBasicInfoByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()));
        Map<Long, BigDecimal> receiveMap = toAmountMap(carCostBasicInfoMapper.sumWaybillByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()), WeeklyCostDetailVO::getReceiveAmount);
        Map<Long, BigDecimal> cashMap = toAmountMap(carCostBasicInfoMapper.sumCashPayByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()), WeeklyCostDetailVO::getCashAmount);
        Map<Long, BigDecimal> specialOilMap = toAmountMap(carCostBasicInfoMapper.sumSpecialOilByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()), WeeklyCostDetailVO::getSpecialCardOilAmount);
        Map<Long, BigDecimal> ordinaryOilMap = toAmountMap(carCostBasicInfoMapper.sumOrdinaryOilByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()), WeeklyCostDetailVO::getOrdinaryCardOilAmount);
        Map<Long, BigDecimal> etcMap = toAmountMap(carCostBasicInfoMapper.sumEtcByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()), WeeklyCostDetailVO::getEtcAmount);
        Map<Long, BigDecimal> ureaMap = toAmountMap(carCostBasicInfoMapper.sumUreaByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()), WeeklyCostDetailVO::getUreaAmount);
        Map<Long, BigDecimal> repairMap = toAmountMap(carCostBasicInfoMapper.sumRepairByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()), WeeklyCostDetailVO::getRepairAmount);
        Map<Long, BigDecimal> maintenanceMap = toAmountMap(carCostBasicInfoMapper.sumMaintenanceByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()), WeeklyCostDetailVO::getMaintenanceAmount);
        Map<Long, BigDecimal> insuranceMap = toAmountMap(carCostBasicInfoMapper.sumInsuranceByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()), WeeklyCostDetailVO::getInsuranceAmount);
        Map<Long, BigDecimal> reviewMap = toAmountMap(carCostBasicInfoMapper.sumReviewByVehicle(
                vehicleIds, query.getStartDate(), query.getEndDate()), WeeklyCostDetailVO::getReviewAmount);

        // 3. 组装每辆车一行（28 字段）
        List<WeeklyCostVO> list = vehicles.stream().map(v -> {
            WeeklyCostVO vo = new WeeklyCostVO();
            Long vehicleId = v.getVehicleId();
            vo.setVehicleId(vehicleId);
            vo.setVehicleNumber(v.getVehicleNumber());
            vo.setWeekStartDate(query.getStartDate());
            vo.setWeekEndDate(query.getEndDate());

            // 里程/油耗/工资（basic_info）
            WeeklyCostDetailVO basic = basicMap.get(vehicleId);
            BigDecimal salary = BigDecimal.ZERO;
            if (basic != null) {
                vo.setHighSpeedMileage(nvl(basic.getHighSpeedMileage()));
                vo.setLowSpeedMileage(nvl(basic.getLowSpeedMileage()));
                vo.setTotalMileage(nvl(basic.getTotalMileage()));
                vo.setOilConsumption(nvl(basic.getOilConsumption()));
                salary = nvl(basic.getSalaryAmount());
            } else {
                vo.setHighSpeedMileage(BigDecimal.ZERO);
                vo.setLowSpeedMileage(BigDecimal.ZERO);
                vo.setTotalMileage(BigDecimal.ZERO);
                vo.setOilConsumption(BigDecimal.ZERO);
            }

            // 应收与各类费用
            BigDecimal receive = receiveMap.getOrDefault(vehicleId, BigDecimal.ZERO);
            BigDecimal cash = cashMap.getOrDefault(vehicleId, BigDecimal.ZERO);
            BigDecimal specialOil = specialOilMap.getOrDefault(vehicleId, BigDecimal.ZERO);
            BigDecimal ordinaryOil = ordinaryOilMap.getOrDefault(vehicleId, BigDecimal.ZERO);
            BigDecimal etc = etcMap.getOrDefault(vehicleId, BigDecimal.ZERO);
            BigDecimal urea = ureaMap.getOrDefault(vehicleId, BigDecimal.ZERO);
            vo.setReceiveAmount(receive);
            vo.setCashAmount(cash);
            vo.setSpecialCardOilAmount(specialOil);
            vo.setOrdinaryCardOilAmount(ordinaryOil);
            vo.setEtcAmount(etc);
            vo.setUreaAmount(urea);
            vo.setRepairAmount(repairMap.getOrDefault(vehicleId, BigDecimal.ZERO));
            vo.setMaintenanceAmount(maintenanceMap.getOrDefault(vehicleId, BigDecimal.ZERO));
            vo.setInsuranceAmount(insuranceMap.getOrDefault(vehicleId, BigDecimal.ZERO));
            vo.setReviewAmount(reviewMap.getOrDefault(vehicleId, BigDecimal.ZERO));

            // 支出 = 工资 + 油费 + 现金 + ETC + 尿素（参考月报口径，不含维修/保养/保险/审车）
            // 利润 = 应收 − 支出
            BigDecimal oil = specialOil.add(ordinaryOil);
            BigDecimal expense = salary.add(oil).add(cash).add(etc).add(urea);
            vo.setExpenseAmount(expense);
            BigDecimal profit = receive.subtract(expense);
            vo.setProfitAmount(profit);

            // 百公里油耗 = 用油量 / 总公里数 × 100
            vo.setOilConsumptionPer100km(percentOf(vo.getOilConsumption(), vo.getTotalMileage()));

            // 7 个占比（分母均为应收运费；应收为 0 时返回 0）
            vo.setCostRatio(percentOf(expense, receive));
            vo.setOilConsumptionRatio(percentOf(oil, receive));
            vo.setUreaRatio(percentOf(urea, receive));
            vo.setEtcRatio(percentOf(etc, receive));
            vo.setSalaryRatio(percentOf(salary, receive));
            vo.setOtherRatio(percentOf(cash, receive));
            vo.setProfitRatio(percentOf(profit, receive));
            return vo;
        }).collect(Collectors.toList());

        return list;
    }

    /**
     * 列表转 vehicleId 索引的 Map
     */
    private Map<Long, WeeklyCostDetailVO> toMap(List<WeeklyCostDetailVO> list) {
        return list.stream().collect(Collectors.toMap(WeeklyCostDetailVO::getVehicleId,
                Function.identity(), (a, b) -> a));
    }

    /**
     * 列表转 vehicleId → 金额的 Map
     */
    private Map<Long, BigDecimal> toAmountMap(List<WeeklyCostDetailVO> list,
                                              Function<WeeklyCostDetailVO, BigDecimal> getter) {
        return list.stream().collect(Collectors.toMap(WeeklyCostDetailVO::getVehicleId,
                e -> nvl(getter.apply(e)), (a, b) -> a));
    }

    /**
     * 百分比：分子 / 分母 × 100，保留两位；分母为 0 返回 0
     */
    private BigDecimal percentOf(BigDecimal numerator, BigDecimal denominator) {
        if (denominator == null || denominator.compareTo(BigDecimal.ZERO) == 0) {
            return BigDecimal.ZERO;
        }
        return nvl(numerator).multiply(BigDecimal.valueOf(100))
                .divide(denominator, 2, RoundingMode.HALF_UP);
    }

    /**
     * 内存分页封装为 PageDTO
     */
    private <T> PageDTO<T> pageResult(List<T> list, WeeklyCostQuery query) {
        long pageIndex = query.getPageIndex() <= 0 ? 1L : query.getPageIndex();
        long pageSize = query.getPageSize() <= 0 ? 10L : query.getPageSize();
        long total = list.size();
        long pages = pageSize <= 0 ? 0 : (total + pageSize - 1) / pageSize;
        int from = (int) Math.min(Math.max((pageIndex - 1) * pageSize, 0), total);
        int to = (int) Math.min(from + pageSize, total);
        PageDTO<T> page = new PageDTO<>();
        page.setPageIndex(pageIndex);
        page.setPageSize(pageSize);
        page.setTotal(total);
        page.setPages(pages);
        page.setRows(new ArrayList<>(list.subList(from, to)));
        return page;
    }

    /**
     * 将补充查询的金额按 waybillId 合并到主行（只覆盖补充行的金额字段）
     */
    private void fillAmount(List<WeeklyCostDetailVO> rows,
                            List<WeeklyCostDetailVO> supplements,
                            Function<WeeklyCostDetailVO, BigDecimal> getter,
                            java.util.function.BiConsumer<WeeklyCostDetailVO, BigDecimal> setter) {
        if (supplements.isEmpty()) {
            return;
        }
        Map<Long, BigDecimal> amountMap = supplements.stream()
                .collect(Collectors.toMap(WeeklyCostDetailVO::getWaybillId,
                        e -> nvl(getter.apply(e)), (a, b) -> a));
        for (WeeklyCostDetailVO row : rows) {
            BigDecimal amount = amountMap.get(row.getWaybillId());
            if (amount != null) {
                setter.accept(row, amount);
            }
        }
    }

    /**
     * null 转零
     */
    private BigDecimal nvl(BigDecimal value) {
        return value == null ? BigDecimal.ZERO : value;
    }
}
