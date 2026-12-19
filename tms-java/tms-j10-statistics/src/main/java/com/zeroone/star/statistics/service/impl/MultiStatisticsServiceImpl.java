package com.zeroone.star.statistics.service.impl;

import com.alibaba.nacos.common.utils.CollectionUtils;
import com.alibaba.nacos.shaded.com.google.common.collect.Lists;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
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
import com.zeroone.star.statistics.constant.CostItemCategoryEnum;
import com.zeroone.star.statistics.entity.*;
import com.zeroone.star.statistics.enums.*;
import com.zeroone.star.statistics.mapper.*;
import com.zeroone.star.statistics.result.CustomerDailyResult;
import com.zeroone.star.statistics.result.CustomerWaybillCountResult;
import com.zeroone.star.statistics.result.OilCardRateResult;
import com.zeroone.star.statistics.result.WaitReceiveOrderResult;
import com.zeroone.star.statistics.service.MultiStatisticsService;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;

import java.math.BigDecimal;
import java.math.RoundingMode;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.time.LocalDate;
import java.time.temporal.ChronoUnit;
import java.util.*;
import java.util.stream.Collectors;

/**
 * 统计数据业务service
 */
@Service
@RequiredArgsConstructor
public class MultiStatisticsServiceImpl implements MultiStatisticsService {

    private final MultiStatisticsMapper statisticsMapper;

    private final EmployeeMapper employeeMapper;

    private final DriverMapper driverMapper;

    private final VehicleMapper vehicleMapper;

    private final WaybillMapper waybillMapper;

    private final MsMultiStatisticsConvertMapper convertMapper;

    private final WaybillCostMapper waybillCostMapper;

    /**
     *  获取外调比例统计信息
     * @param query
     * @return
     */
    @Override
    public PageDTO<OilCardRateVO> statisticsOilCardRateInfo(OilCardRatePageQuery query) {
        //设置查询条件
        query.setSettleMode(WaybillSettleModeEnum.ARRIVE_PAY.getValue());
        query.setExcludeStatus(WaybillStatusEnum.CANCEL.getValue());
        Page page = new Page<>(query.getPageIndex(), query.getPageSize());
        //查询应付金额信息
        List<OilCardRateResult> payableAmountInfoList = statisticsMapper.queryWaybillInfo(page, query);
        if (payableAmountInfoList.isEmpty()) {
            return PageDTO.create(page);
        }

        //查询员工信息
        Set<Long> employeeIds = payableAmountInfoList.stream()
                .map(OilCardRateResult::getEmployeeId)
                .collect(Collectors.toSet());
        List<EmployeeDO> employeeInfoList = employeeMapper.selectByIds(employeeIds);
        Map<Long, String> employeeInfoMap = employeeInfoList.stream()
                .collect(Collectors.toMap(EmployeeDO::getEmployeeId, EmployeeDO::getActualName));

        //查询油卡充值信息
        List<Integer> auditStatusList = Lists.newArrayList(FlowAuditStatusEnum.PROCESSING.getValue(),
                FlowAuditStatusEnum.PASS.getValue(),
                FlowAuditStatusEnum.WAIT.getValue());
        List<OilCardRateResult> oilCardRechargeInfoList = statisticsMapper.queryOilCardRechargeAmount(employeeIds, auditStatusList, query);
        Map<Long, List<OilCardRateResult>> oilCardRechargeInfoMap = oilCardRechargeInfoList.stream()
                .collect(Collectors.groupingBy(OilCardRateResult::getEmployeeId));

        List<OilCardRateVO> dataList = new ArrayList<>();
        for(OilCardRateResult result : payableAmountInfoList){
            Long employeeId = result.getEmployeeId();
            OilCardRateVO vo = new OilCardRateVO();
            BigDecimal payableAmount = result.getPayableAmount() == null ? BigDecimal.ZERO : result.getPayableAmount();
            BigDecimal rechargeAmount = oilCardRechargeInfoMap
                    .getOrDefault(employeeId, List.of())
                    .stream()
                    .findFirst()
                    .map(OilCardRateResult::getOilCardRechargeAmount)
                    .orElse(BigDecimal.ZERO);
            //计算比例
            BigDecimal rate;
            if (payableAmount.compareTo(BigDecimal.ZERO) <= 0) {
                rate = BigDecimal.ZERO;
            } else {
                rate = rechargeAmount.multiply(BigDecimal.valueOf(100)).divide(payableAmount, 2, RoundingMode.HALF_UP);
            }

            //封装vo
            vo.setEmployeeName(employeeInfoMap.get(employeeId));
            vo.setOilCardAmount(rechargeAmount);
            vo.setPayableAmount(payableAmount);
            vo.setOilCardRate(rate);
            dataList.add(vo);
        }
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), dataList);
    }

    /**
     * 获取车辆运单统计信息
     * @param query
     * @return
     */
    @Override
    public PageDTO<VehicleWaybillStatisticsVO> statisticsVehicleWaybillInfo(VehicleWaybillStatisticsPageQuery query) {
        //设置查询参数
        query.setExcludeStatus(WaybillStatusEnum.CANCEL.getValue());
        Page page = new Page(query.getPageIndex(), query.getPageSize());

        //查询车辆的id和总运单数，已经为降序
        List<VehicleWaybillStatisticsVO> dataList = statisticsMapper.queryVehicleWaybillCount(page, query);
        //没数据直接返回
        if(CollectionUtils.isEmpty(dataList)){
            return PageDTO.create(page);
        }

        //查询车牌号信息
        Set<Long> vehicleIds = dataList.stream()
                .map(VehicleWaybillStatisticsVO::getVehicleId)
                .collect(Collectors.toSet());
        List<Vehicle> vehicleList = vehicleMapper.selectByIds(vehicleIds);
        Map<Long, String> vehicleNumberInfoMap = vehicleList.stream()
                .collect(Collectors.toMap(Vehicle::getVehicleId, Vehicle::getVehicleNumber));

        //查询运单获取司机ids
        List<Waybill> waybillList = waybillMapper.selectByVehicleIds(vehicleIds, query);
        Set<Long> driverIds = waybillList.stream()
                .map(Waybill::getDriverId)
                .collect(Collectors.toSet());
        //车辆Id可能对应多个司机
        Map<Long, List<Waybill>> vehicleDriverInfoMap = waybillList.stream()
                .collect(Collectors.groupingBy(Waybill::getVehicleId));

        //查询司机姓名信息
        List<Driver> drivers = driverMapper.selectByIds(driverIds);
        Map<Long, String> driverNameInfoMap = drivers.stream()
                .collect(Collectors.toMap(Driver::getDriverId, Driver::getDriverName));

        //封装VO
        for (int i = 0; i < dataList.size(); i++) {
            VehicleWaybillStatisticsVO vo = dataList.get(i);
            Long vehicleId = vo.getVehicleId();
            vo.setVehicleNumber(vehicleNumberInfoMap.get(vehicleId));

            List<String> driverNameList = new ArrayList<>();
            List<Waybill> driverInfoList = vehicleDriverInfoMap.get(vehicleId);
            for(Waybill driverInfo : driverInfoList){
                driverNameList.add(driverNameInfoMap.get(driverInfo.getDriverId()));
            }
            vo.setDriverNameList(driverNameList);
            vo.setRank((int) ((page.getCurrent() - 1) * page.getSize() + i + 1));
        }
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), dataList);
    }

    /**
     * 分页查询待收款订单数据
     * @param query
     * @return
     */
    @Override
    public PageDTO<WaitReceiveOrderAmountVO> statisticsWaitReceiveOrderInfo(WaitReceiveOrderPageQuery query) {
        //设置查询参数
        query.setCheckStatus(CheckStatusEnum.CHECK.getValue());
        query.setShipperSaleType(PrincipalTypeEnum.MANAGER.getValue());
        query.setInvoiceStatusList(List.of(InvoiceStatusEnum.PORTION_INVOICE.getValue(), InvoiceStatusEnum.INVOICE.getValue()));
        Page page = new Page(query.getPageIndex(), query.getPageSize());
        //查询出待收款的收款单信息,已经为总金额降序
        List<WaitReceiveOrderResult> results = statisticsMapper.queryWaitReceiveOrderInfo(page, query);
        if(CollectionUtils.isEmpty(results)){
            return PageDTO.create(page);
        }

        Set<Long> employeeIds = results.stream()
                .map(WaitReceiveOrderResult::getEmployeeId)
                .collect(Collectors.toSet());
        //查询收款单负责人员工的姓名
        List<EmployeeDO> employeeInfoList = employeeMapper.selectByIds(employeeIds);
        Map<Long, String> employeeInfoMap = employeeInfoList.stream()
                .collect(Collectors.toMap(EmployeeDO::getEmployeeId, EmployeeDO::getActualName));

        List<WaitReceiveOrderAmountVO> dataList = new ArrayList<>();
        for(WaitReceiveOrderResult order : results){
            //计算余额
            BigDecimal verificationAmount = order.getVerificationAmount();
            BigDecimal waitReceiveAmount = order.getTotalAmount().subtract(verificationAmount);
            //计算逾期时间
            int overdueDays = (int) ChronoUnit.DAYS.between(order.getAccountPeriodDate(), LocalDate.now());
            overdueDays = Math.max(0, overdueDays);

            WaitReceiveOrderAmountVO vo = convertMapper.toWaitReceiveOrderAmountVO(order);
            vo.setWaitReceiveAmount(waitReceiveAmount);
            vo.setOverdueDays(overdueDays);
            vo.setManagerName(employeeInfoMap.get(order.getEmployeeId()));
            dataList.add(vo);
        }
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), dataList);
    }

    /**
     * 查询客服一个月中每日的运单数量
     * @param query
     * @return
     */
    @Override
    public PageDTO<CustomerWaybillCountVO> statisticsCustomerWaybillCountInfo(CustomerWaybillCountPageQuery query) {
        //设置查询参数
        query.setExcludeOrderStatus(OrderStatusEnum.CANCEL.getValue());
        query.setExcludeWaybillStatus(WaybillStatusEnum.CANCEL.getValue());
        Page page = new Page(query.getPageIndex(), query.getPageSize());
        //查询运单数据
        List<CustomerWaybillCountResult> results = statisticsMapper.queryWaybillCount(page, query);
        if(CollectionUtils.isEmpty(results)){
            return PageDTO.create(page);
        }

        //查询员工姓名
        Set<Long> employeeIds = results.stream()
                .map(CustomerWaybillCountResult::getCreateUserId)
                .collect(Collectors.toSet());
        List<EmployeeDO> employeeDOList = employeeMapper.selectByIds(employeeIds);
        Map<Long, String> employeeInfoMap = employeeDOList.stream()
                .collect(Collectors.toMap(EmployeeDO::getEmployeeId, EmployeeDO::getActualName));

        //查询每一天的运单数量
        List<CustomerWaybillCountResult> resultList = statisticsMapper.queryWaybillCountByDay(employeeIds, query);
        Map<String, List<CustomerWaybillCountResult>> dayWaybillAmountMap = resultList.stream()
                .collect(Collectors.groupingBy(r -> r.getCreateUserId() + "," + r.getBusinessTypeName()));

        //封装VO
        List<CustomerWaybillCountVO> dataList = new ArrayList<>();
        for(CustomerWaybillCountResult result : results){
            CustomerWaybillCountVO vo = new CustomerWaybillCountVO();

            //封装每天的运单数量
            Integer[] dayWaybillCountList = new Integer[31];
            Arrays.fill(dayWaybillCountList, 0);
            List<CustomerWaybillCountResult> dayWaybillAmountInfo = dayWaybillAmountMap.getOrDefault(result.getCreateUserId() + "," + result.getBusinessTypeName(), new ArrayList<>());
            for(CustomerWaybillCountResult amount : dayWaybillAmountInfo){
                dayWaybillCountList[amount.getDateIndex() - 1] = amount.getWaybillAmount();
            }

            vo.setWaybillCount(List.of(dayWaybillCountList));
            vo.setWaybillTotal(result.getWaybillAmount());
            vo.setEmployeeName(employeeInfoMap.get(result.getCreateUserId()));
            vo.setTripType(result.getBusinessTypeName());

            dataList.add(vo);
        }

        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), dataList);
    }

    /**
     * 统计客户一段时间内的订单信息
     * @param query
     * @return
     */
    @Override
    public PageDTO<CustomerDailyVO> statisticsCustomerDailyInfo(CustomerDailyQuery query) {
        //设置查询参数
        Page page = new Page(query.getPageIndex(), query.getPageSize());
        query.setExcludeStatus(WaybillStatusEnum.CANCEL.getValue());
        query.setType(PrincipalTypeEnum.MANAGER.getValue());
        List<CustomerDailyVO> voList = statisticsMapper.queryShipperWaybillInfo(page, query);
        if(CollectionUtils.isEmpty(voList)){
            return PageDTO.create(page);
        }

        //查询取消订单的数量
        Set<Long> shipperIds = voList.stream()
                .map(CustomerDailyVO::getShipperId)
                .collect(Collectors.toSet());
        query.setOrderStatus(OrderStatusEnum.CANCEL.getValue());
        List<CustomerDailyVO> orderCount = statisticsMapper.queryCancelOrderCount(query, shipperIds);
        Map<Long, Integer> cancelOrderCountMap = orderCount.stream()
                .collect(Collectors.toMap(CustomerDailyVO::getShipperId, CustomerDailyVO::getWaybillCount));

        //查询运单信息
        List<CustomerDailyResult> results = statisticsMapper.queryWaybillIds(query, shipperIds);
        Set<Long> waybillIds = results.stream()
                .map(CustomerDailyResult::getWaybillId)
                .collect(Collectors.toSet());
        Map<Long, Set<Long>> waybillIdMap = results.stream()
                .collect(Collectors.groupingBy(CustomerDailyResult::getShipperId, Collectors.mapping(CustomerDailyResult::getWaybillId, Collectors.toSet())));
        List<WaybillCost> waybillInfos = waybillCostMapper.selectByIds(waybillIds);

        //查询开票金额
        List<CustomerDailyVO> invoiceList = statisticsMapper.queryInvoiceInfo(waybillIds, Boolean.TRUE, InvoiceStatusEnum.INVOICE.getValue(), CheckStatusEnum.CANCEL.getValue());
        //查询未开票但已核销金额,也算在开票金额中
        invoiceList.addAll(statisticsMapper.queryNonInvoiceInfo(waybillIds, Boolean.FALSE, CheckStatusEnum.CHECK.getValue()));
        Map<Long, List<BigDecimal>> invoiceMap = invoiceList.stream()
                .collect(Collectors.groupingBy(CustomerDailyVO::getShipperId, Collectors.mapping(CustomerDailyVO::getInvoiceAmount, Collectors.toList())));

        //查询未收回账单信息
        query.setAccountPeriodDate(LocalDate.now());
        query.setVerificationFlag(false);
        List<CustomerDailyResult> overdueInfo = statisticsMapper.queryOverdueOrderInfo(query, shipperIds);
        Set<Long> overdueReceiveOrderIds = overdueInfo.stream()
                .map(CustomerDailyResult::getReceiveOrderId)
                .collect(Collectors.toSet());
        Map<Long, BigDecimal> verificationAmountMap = null;
        if(CollectionUtils.isNotEmpty(overdueReceiveOrderIds)){
            List<CustomerDailyResult> receiveOrderList = statisticsMapper.queryReceiveOrderInfo(overdueReceiveOrderIds);
            verificationAmountMap = receiveOrderList.stream()
                    .collect(Collectors.groupingBy(CustomerDailyResult::getShipperId, Collectors.reducing(BigDecimal.ZERO, CustomerDailyResult::getTotalAmount, BigDecimal::add)));
        }
        if(verificationAmountMap!= null){
            for(CustomerDailyResult overdueOrder : overdueInfo){
                BigDecimal verificationAmount = verificationAmountMap.getOrDefault(overdueOrder.getReceiveOrderId(), BigDecimal.ZERO);
                overdueOrder.setTotalAmount(overdueOrder.getTotalAmount().subtract(verificationAmount));
            }
        }
        Map<Long, BigDecimal> unRecoveredAmountMap = overdueInfo.stream()
                .collect(Collectors.groupingBy(CustomerDailyResult::getShipperId, Collectors.reducing(BigDecimal.ZERO, CustomerDailyResult::getTotalAmount, BigDecimal::add)));

        //查询应收账款金额
        List<CustomerDailyResult> receiveCostAmountList = statisticsMapper.queryReceiveCostAmount(waybillIds, CheckStatusEnum.CANCEL.getValue(), InvoiceStatusEnum.INVOICE.getValue());

        //查询去年同期下单
        query.setStartDate(query.getStartDate().minusYears(1));
        query.setEndDate(query.getEndDate().minusYears(1));
        List<CustomerDailyVO> lastYearVoList = statisticsMapper.queryLastYearWaybillInfo(query, shipperIds);
        Map<Long, CustomerDailyVO> lastYearWaybillMap = lastYearVoList.stream()
                .collect(Collectors.toMap(CustomerDailyVO::getShipperId, e -> e));

        //封装VO
        for (CustomerDailyVO vo : voList) {
            Long shipperId = vo.getShipperId();
            vo.setCancelOrderCount(cancelOrderCountMap.get(shipperId));
            Set<Long> waybillIdInfo = waybillIdMap.get(shipperId);
            CustomerDailyVO lastYearWaybillInfo = lastYearWaybillMap.get(shipperId);
            if(lastYearWaybillInfo == null){
                vo.setLastYearWaybillCount(0);
                vo.setLastYearWaybillReceiveAmount(BigDecimal.ZERO);
            }
            else {
                vo.setLastYearWaybillCount(lastYearWaybillInfo.getLastYearWaybillCount());
                vo.setLastYearWaybillReceiveAmount(lastYearWaybillInfo.getLastYearWaybillReceiveAmount());
            }
            BigDecimal invoiceAmount = invoiceMap.get(shipperId)
                    .stream()
                    .reduce(BigDecimal.ZERO, BigDecimal::add);
            vo.setInvoiceAmount(invoiceAmount);
            BigDecimal receiveCostAmount = receiveCostAmountList.stream()
                    .filter(e -> waybillIdInfo.contains(e.getWaybillId()))
                    .map(CustomerDailyResult::getReceiveAmount)
                    .reduce(BigDecimal.ZERO, BigDecimal::add);
            vo.setReceiveCostAmount(receiveCostAmount);
            List<WaybillCost> waybillCosts = waybillInfos.stream()
                    .filter(e -> waybillIdInfo.contains(e.getWaybillId()))
                    .collect(Collectors.toList());
            //运费金额
            BigDecimal freightAmount = waybillCosts.stream()
                    .filter(e -> !CostItemCategoryEnum.EXCEPTION_COST.equalsValue(e.getCostItemCategory()))
                    .map(WaybillCost::getCostAmount)
                    .reduce(BigDecimal.ZERO, BigDecimal::add);
            vo.setFreightAmount(freightAmount);
            //异常金额
            BigDecimal exceptionAmount = waybillCosts.stream()
                    .filter(e -> CostItemCategoryEnum.EXCEPTION_COST.equalsValue(e.getCostItemCategory()))
                    .map(WaybillCost::getCostAmount)
                    .reduce(BigDecimal.ZERO, BigDecimal::add);
            vo.setExceptionAmount(exceptionAmount);
            vo.setTaxRate(new BigDecimal("0.09"));
            //计算增长率
            BigDecimal currentAmount = vo.getReceiveAmount();
            BigDecimal lastYearAmount = vo.getLastYearWaybillReceiveAmount();
            BigDecimal rate = BigDecimal.ZERO;
            if(lastYearAmount.compareTo(BigDecimal.ZERO) > 0){
                BigDecimal diff = currentAmount.subtract(lastYearAmount).setScale(4, RoundingMode.HALF_UP);
                if(diff.compareTo(BigDecimal.ZERO) != 0){
                    rate = diff.multiply(new BigDecimal("100"))
                            .divide(lastYearAmount, 4, RoundingMode.HALF_UP)
                            .setScale(2, RoundingMode.HALF_UP);
                }
            }
            vo.setRate(rate);
            vo.setWaitInvoiceAmount(vo.getReceiveAmount().subtract(vo.getInvoiceAmount()).setScale(2, RoundingMode.HALF_UP));
            vo.setUnRecoveredAmount(unRecoveredAmountMap.getOrDefault(shipperId, BigDecimal.ZERO));
        }
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), voList);
    }
}
