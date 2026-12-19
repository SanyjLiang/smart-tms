package com.zeroone.star.j9.transport.waybill.service.impl;


import cn.hutool.core.convert.Convert;
import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j9.transport.contract.entity.ContractDO;
import com.zeroone.star.j9.transport.contract.mapper.ContractMapper;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.zeroone.star.j9.transport.order.constant.OrderConstants;
import com.zeroone.star.j9.transport.order.entity.OrderDO;
import com.zeroone.star.j9.transport.order.entity.OrderPathDO;
import com.zeroone.star.j9.transport.waybill.entity.DriverDO;
import com.zeroone.star.j9.transport.waybill.entity.EmployeeDO;
import com.zeroone.star.j9.transport.waybill.entity.FleetDO;
import com.zeroone.star.j9.transport.waybill.entity.MaterialCabinetDO;
import com.zeroone.star.j9.transport.waybill.entity.ReceiveOrderDO;
import com.zeroone.star.j9.transport.waybill.entity.ReceiveOrderWaybillDO;
import com.zeroone.star.j9.transport.waybill.entity.ShipperDO;
import com.zeroone.star.j9.transport.waybill.entity.VehicleDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillPathDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillVoucherDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillFeeMapper;
import com.zeroone.star.j9.transport.waybill.entity.WaybillSplitTransportDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillRouteMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillVoucherMapper;
import com.zeroone.star.j9.transport.waybill.service.WaybillService;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillAccessSupport;
import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import java.util.HashMap;
import org.springframework.beans.factory.annotation.Value;
import com.zeroone.star.j9.transport.waybill.entity.WaybillGoodsDO;
import com.zeroone.star.j9.transport.order.entity.OrderGoodsDO;
import com.zeroone.star.j9.transport.waybill.entity.PayOrderDO;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillOperationSupport;
import com.zeroone.star.project.dto.j9.waybill.FinishTransportDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillAddDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillAuditUpdateDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillUpdateDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillLeadSealContainerUpdateDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillExportVO;
import com.zeroone.star.project.dto.j9.waybill.WaybillContractCreateDTO;
import com.zeroone.star.project.query.j9.waybill.WaybillExportQuery;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.query.j9.waybill.WaybillPageQuery;
import com.zeroone.star.project.vo.j9.waybill.FinishTransportVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillAttachmentVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillDetailVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillGoodsVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillListVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillPathVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillPayableCostVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillReceiveCostVO;
import lombok.RequiredArgsConstructor;
import org.springframework.beans.BeanUtils;
import jakarta.servlet.http.HttpServletResponse;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.math.RoundingMode;
import java.io.IOException;
import java.util.Collection;
import java.sql.Timestamp;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.ZoneId;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Objects;
import java.util.function.Function;
import java.util.stream.Collectors;
import java.util.stream.Stream;
import java.util.Set;
import java.util.concurrent.ThreadLocalRandom;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * 运单业务实现：完成运输、新增、修改、审核状态。
 *
 * <p>企业隔离：新增按订单所属企业校验；修改/审核先按企业锁定运单，
 * 更新 SQL 再带 enterprise_id 条件。业务失败统一抛 BusinessException。</p>
 */
@Service
@RequiredArgsConstructor
public class WaybillServiceImpl implements WaybillService {

    private static final int WAYBILL_SERIAL_NUMBER_ID = 4;

    /**
     * 合同编号规则行（参考项目 t_serial_number id=6，格式 HT[yyyy][mm][dd][nnnn]）。
     */
    private static final int CONTRACT_SERIAL_NUMBER_ID = 6;

    /**
     * 审核状态迁移：1待审核、2审核中、3审核通过、4审核驳回、5已抄送、9审核撤销。
     */
    private static final Map<Integer, Set<Integer>> AUDIT_TRANSITIONS = Map.of(
            1, Set.of(2, 3, 4, 9),
            2, Set.of(3, 4, 9),
            3, Set.of(9),
            4, Set.of(1, 2, 9),
            5, Set.of(9),
            9, Set.of(1)
    );

    private static final BigDecimal PERCENT_BASE = BigDecimal.valueOf(100);
    private static final int LOAD_VOUCHER_TYPE = 1;
    private static final int UNLOAD_VOUCHER_TYPE = 2;
    private static final int PICK_UP_CONTAINER = 1;
    private static final int LOAD_GOODS = 2;
    private static final int UNLOAD_GOODS = 3;
    private static final int RETURN_CONTAINER = 4;
    private static final int PAY_NOT_SUBMITTED = 0;
    private static final int RECEIVE_VERIFIED = 1;
    private final WaybillMapper waybillMapper;
    private final WaybillRouteMapper pathMapper;
    private final WaybillAccessSupport access;
    private final UserHolder userHolder;
    private final ExcelComponent excelComponent;
    private final WaybillVoucherMapper voucherMapper;
    private final ContractMapper contractMapper;
    private final WaybillOperationSupport operationSupport;
    /** 是否启用审批流程（作废需撤销审批时读取） */
    @org.springframework.beans.factory.annotation.Value("${workflow.enabled:false}")
    private boolean workflowEnabled;
    private final WaybillFeeMapper feeMapper;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public FinishTransportVO finishTransport(FinishTransportDTO dto) {
        WaybillDO waybill = access.lockWaybill(dto.getWaybillId());
        if (Objects.equals(waybill.getWaybillStatus(), 30)) {
            if (waybill.getCompleteTime() == null) {
                throw new BusinessException(ResultStatus.FAIL, "运单完成时间缺失，请联系管理员核查");
            }
            return toFinishVO(waybill);
        }
        WaybillAccessSupport.requireStatus(waybill, List.of(20), "仅运输中的运单可以完成运输");
        WaybillAccessSupport.requireUpdated(waybillMapper.finishTransport(waybill.getWaybillId(), waybill.getEnterpriseId()));
        return toFinishVO(waybillMapper.selectForUpdate(waybill.getWaybillId(), waybill.getEnterpriseId()));
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addWaybill(WaybillAddDTO dto) {
        Long enterpriseId = access.requireEnterpriseId();
        OrderDO order = waybillMapper.selectOrderForCreate(dto.getOrderId(), enterpriseId);
        if (order == null) {
            throw new BusinessException(ResultStatus.FAIL, "订单不存在或无权访问");
        }
        if (Boolean.TRUE.equals(order.getSplitTransportFlag()) && dto.getSplitTransportForm() == null) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID, "分段运输请输入本段结束地址");
        }

        UserDTO user = userHolder.getCurrentUser();
        Long createUserId = user == null ? 0L : Convert.toLong(user.getId(), 0L);
        String createUserName = user == null ? "system" : user.getUsername();

        List<OrderPathDO> orderPaths = waybillMapper.selectOrderPaths(String.valueOf(dto.getOrderId()));
        BigDecimal cashAmount = nullToZero(dto.getCashAmount());
        BigDecimal oilCardAmount = nullToZero(dto.getOilCardAmount());
        Integer settleType = dto.getFleetId() == null ? 10 : 20;

        WaybillDO waybill = new WaybillDO();
        waybill.setWaybillNumber(generateWaybillNumber());
        waybill.setSplitTransportFlag(Boolean.TRUE.equals(order.getSplitTransportFlag()));
        waybill.setOrderId(order.getOrderId());
        waybill.setShipperId(order.getShipperId());
        waybill.setEnterpriseId(enterpriseId);
        waybill.setOrderType(order.getOrderType());
        waybill.setTaxPoint(order.getTaxPoint());
        waybill.setNftEnterpriseId(order.getNftEnterpriseId());

        waybill.setSettleType(settleType);
        waybill.setSettleMode(dto.getSettleMode());
        waybill.setDriverId(dto.getDriverId());
        waybill.setVehicleId(dto.getVehicleId());
        waybill.setFleetId(dto.getFleetId());

        waybill.setReceiveAmount(nullToZero(dto.getReceiveAmount()));
        waybill.setPayableCashAmount(cashAmount);
        waybill.setPayableOilCardAmount(oilCardAmount);
        waybill.setPayableAmount(cashAmount.add(oilCardAmount));
        waybill.setProfitAmount(BigDecimal.ZERO);
        waybill.setSalaryAmount(BigDecimal.ZERO);
        waybill.setCarCostAmount(BigDecimal.ZERO);
        waybill.setPaidAmount(BigDecimal.ZERO);
        waybill.setSubmitReceiveFlag(Boolean.FALSE);
        waybill.setCashPayStatus(0);
        waybill.setOilCardPayStatus(0);
        waybill.setPayStatus(0);

        waybill.setWaybillStatus(20);
        waybill.setAuditStatus(1);
        waybill.setTransportMode(dto.getTransportMode());
        waybill.setBusinessDate(dto.getBusinessDate() == null ? null : dto.getBusinessDate().atStartOfDay());
        waybill.setLoadTime(dto.getLoadTime());
        waybill.setUnloadTime(dto.getUnloadTime());
        waybill.setRemark(dto.getRemark());
        waybill.setDistance(order.getDistance() == null ? 0L : order.getDistance());
        waybill.setRouteName(buildRouteName(orderPaths));
        waybill.setCreateUserId(createUserId);
        waybill.setCreateUserName(createUserName);

        waybillMapper.insert(waybill);
        Long waybillId = waybill.getWaybillId();

        saveWaybillPaths(waybillId, orderPaths);
        saveSplitTransport(waybillId, dto);

        // 货物、费用表由对应模块处理，本模块只落运单、路线、分段运输三张表。
        return waybillId;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void updateWaybill(WaybillUpdateDTO dto) {
        WaybillDO waybill = access.lockWaybill(dto.getWaybillId());
        Integer settleType = dto.getSettleType();
        if (settleType == null) {
            settleType = dto.getFleetId() == null ? 10 : 20;
        }
        if (settleType == 20 && dto.getFleetId() == null) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID, "车队结算时车队不能为空");
        }

        WaybillDO update = new WaybillDO();
        update.setWaybillId(dto.getWaybillId());
        update.setSettleMode(dto.getSettleMode());
        update.setSettleType(settleType);
        update.setTransportMode(dto.getTransportMode());
        update.setDriverId(dto.getDriverId());
        update.setVehicleId(dto.getVehicleId());
        update.setFleetId(settleType == 10 ? null : dto.getFleetId());
        update.setBusinessDate(dto.getBusinessDate() == null ? null : dto.getBusinessDate().atStartOfDay());
        update.setLoadTime(dto.getLoadTime());
        update.setUnloadTime(dto.getUnloadTime());
        update.setRemark(dto.getRemark());

        WaybillAccessSupport.requireUpdated(waybillMapper.updateWaybill(update, waybill.getEnterpriseId()));
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void updateWaybillAuditStatus(WaybillAuditUpdateDTO dto) {
        WaybillDO waybill = access.lockWaybill(dto.getWaybillId());
        Integer current = waybill.getAuditStatus() == null ? 1 : waybill.getAuditStatus();
        Integer target = dto.getAuditStatus();
        if (Objects.equals(current, target)) {
            return;
        }
        Set<Integer> allowed = AUDIT_TRANSITIONS.getOrDefault(current, Set.of());
        if (!allowed.contains(target)) {
            throw new BusinessException(ResultStatus.FAIL, "当前审核状态不允许变更为目标状态");
        }
        WaybillAccessSupport.requireUpdated(
                waybillMapper.updateAuditStatus(dto.getWaybillId(), waybill.getEnterpriseId(), target));
    }

    /**
     * 将订单路线复制成运单路线，并在同一事务内批量写入。
     */
    private void saveWaybillPaths(Long waybillId, List<OrderPathDO> orderPaths) {
        if (orderPaths == null || orderPaths.isEmpty()) {
            return;
        }
        String waybillIdText = String.valueOf(waybillId);
        List<WaybillPathDO> paths = new ArrayList<>(orderPaths.size());
        for (OrderPathDO orderPath : orderPaths) {
            WaybillPathDO path = new WaybillPathDO();
            BeanUtils.copyProperties(orderPath, path);
            path.setWaybillPathId(IdWorker.getId());
            path.setWaybillId(waybillIdText);
            paths.add(path);
        }
        if (pathMapper.insertBatch(paths) != paths.size()) {
            throw new BusinessException(ResultStatus.FAIL, "路线地点写入不完整，请重试");
        }
    }

    private void saveSplitTransport(Long waybillId, WaybillAddDTO dto) {
        if (dto.getSplitTransportForm() == null) {
            return;
        }
        WaybillSplitTransportDO split = new WaybillSplitTransportDO();
        BeanUtils.copyProperties(dto.getSplitTransportForm(), split);
        split.setSplitTransportId(IdWorker.getId());
        split.setWaybillId(waybillId);
        split.setDriverId(dto.getDriverId());
        if (waybillMapper.insertSplitTransport(split) != 1) {
            throw new BusinessException(ResultStatus.FAIL, "分段运输信息写入失败");
        }
    }

    private FinishTransportVO toFinishVO(WaybillDO waybill) {
        FinishTransportVO result = new FinishTransportVO();
        BeanUtils.copyProperties(waybill, result);
        return result;
    }

    /**
     * 按参考项目 t_serial_number 规则生成运单号：
     * 读取 serial_number_id=4 的规则，按 day 重置，随机步长递增，格式 TYD[yyyy][mm][dd][nnnn]。
     */
    private String generateWaybillNumber() {
        return generateSerialNumber(WAYBILL_SERIAL_NUMBER_ID, "运单号规则不存在，请联系管理员");
    }

    /**
     * 按 t_serial_number 规则生成编号：锁规则行 FOR UPDATE，按周期重置、随机步长递增、逐日记录。
     */
    private String generateSerialNumber(int serialNumberId, String missingRuleMessage) {
        Map<String, Object> config = waybillMapper.selectSerialNumberForUpdate(serialNumberId);
        if (config == null) {
            throw new BusinessException(ResultStatus.FAIL, missingRuleMessage);
        }

        String format = String.valueOf(config.get("format"));
        String ruleType = String.valueOf(config.get("rule_type")).toLowerCase(Locale.ROOT);
        int initNumber = ((Number) config.get("init_number")).intValue();
        int stepRange = ((Number) config.get("step_random_range")).intValue();
        Long lastNumber = config.get("last_number") == null
                ? null : ((Number) config.get("last_number")).longValue();
        LocalDateTime lastTime = toLocalDateTime(config.get("last_time"));
        LocalDateTime now = LocalDateTime.now();

        boolean reset = lastTime == null || !samePeriod(ruleType, lastTime, now);
        long nextNumber = reset || lastNumber == null ? initNumber : lastNumber;
        int step = stepRange > 1 ? ThreadLocalRandom.current().nextInt(1, stepRange + 1) : 1;
        nextNumber += step;

        waybillMapper.updateSerialNumber(serialNumberId, nextNumber, now);

        LocalDate recordDate = now.toLocalDate();
        Map<String, Object> record = waybillMapper.selectSerialNumberRecord(serialNumberId, recordDate);
        if (record == null) {
            waybillMapper.insertSerialNumberRecord(serialNumberId, recordDate, nextNumber, now, 1);
        } else {
            waybillMapper.updateSerialNumberRecord(serialNumberId, recordDate, nextNumber, now, 1);
        }

        return formatNumber(format, now, nextNumber);
    }

    private boolean samePeriod(String ruleType, LocalDateTime lastTime, LocalDateTime now) {
        return switch (ruleType) {
            case "year" -> lastTime.getYear() == now.getYear();
            case "month" -> lastTime.getYear() == now.getYear()
                    && lastTime.getMonthValue() == now.getMonthValue();
            case "day" -> lastTime.getYear() == now.getYear()
                    && lastTime.getDayOfYear() == now.getDayOfYear();
            default -> false;
        };
    }

    private String formatNumber(String format, LocalDateTime now, long number) {
        String result = format
                .replace("[yyyy]", String.valueOf(now.getYear()))
                .replace("[mm]", String.format(Locale.ROOT, "%02d", now.getMonthValue()))
                .replace("[dd]", String.format(Locale.ROOT, "%02d", now.getDayOfMonth()));
        Matcher matcher = Pattern.compile("\\[(n+)\\]").matcher(result);
        if (matcher.find()) {
            int width = matcher.group(1).length();
            result = matcher.replaceFirst(String.format(Locale.ROOT, "%0" + width + "d", number));
        }
        return result;
    }

    private LocalDateTime toLocalDateTime(Object value) {
        if (value instanceof LocalDateTime localDateTime) {
            return localDateTime;
        }
        if (value instanceof Timestamp timestamp) {
            return timestamp.toLocalDateTime();
        }
        if (value instanceof java.util.Date date) {
            return LocalDateTime.ofInstant(date.toInstant(), ZoneId.systemDefault());
        }
        return null;
    }

    private String buildRouteName(List<OrderPathDO> orderPaths) {
        if (orderPaths == null || orderPaths.isEmpty()) {
            return "";
        }
        String loadCity = orderPaths.stream()
                .filter(path -> Integer.valueOf(2).equals(path.getType()))
                .map(OrderPathDO::getCityName)
                .filter(Objects::nonNull)
                .findFirst()
                .orElse("");
        String unloadCity = orderPaths.stream()
                .filter(path -> Integer.valueOf(3).equals(path.getType()))
                .map(OrderPathDO::getCityName)
                .filter(Objects::nonNull)
                .reduce((first, second) -> second)
                .orElse("");
        if (loadCity.isBlank() && unloadCity.isBlank()) {
            return "";
        }
        return loadCity + "-" + unloadCity;
    }

    private BigDecimal nullToZero(BigDecimal value) {
        return value == null ? BigDecimal.ZERO : value;
    }


    /** {@inheritDoc} */
    @Override
    public PageDTO<WaybillListVO> listWaybills(WaybillPageQuery query) {
        Long enterpriseId = access.requireEnterpriseId();
        IPage<WaybillDO> page = waybillMapper.selectWaybillPage(
                new Page<>(query.getPageIndex(), query.getPageSize()), query, enterpriseId);
        List<WaybillDO> waybills = page.getRecords();
        List<WaybillListVO> rows = waybills.isEmpty() ? List.of() : listWaybillViews(waybills);
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), rows);
    }

    /**
     * 按关联主键批量读取当前页资料，再按原分页顺序组装各行。
     *
     * @param waybills DAO 返回的当前页运单
     * @return 已补齐可用关联资料的运单列表项
     */
    private List<WaybillListVO> listWaybillViews(List<WaybillDO> waybills) {
        List<Long> waybillIds = listIds(waybills, WaybillDO::getWaybillId);
        Map<Long, OrderDO> orders = indexById(
                waybillMapper.selectOrdersByIds(listIds(waybills, WaybillDO::getOrderId)), OrderDO::getOrderId);
        Map<Long, ShipperDO> shippers = indexById(
                waybillMapper.selectShippersByIds(listIds(waybills, WaybillDO::getShipperId)), ShipperDO::getShipperId);
        Map<Long, DriverDO> drivers = indexById(
                waybillMapper.selectDriversByIds(listIds(waybills, WaybillDO::getDriverId)), DriverDO::getDriverId);
        Map<Long, VehicleDO> vehicles = indexById(
                waybillMapper.selectVehiclesByIds(listIds(waybills, WaybillDO::getVehicleId)), VehicleDO::getVehicleId);
        Map<Long, FleetDO> fleets = indexById(
                waybillMapper.selectFleetsByIds(listIds(waybills, WaybillDO::getFleetId)), FleetDO::getFleetId);
        // 调度和销售来自订单，客服来自货主资料，合并员工主键后只查一次。
        List<Long> employeeIds = Stream.concat(
                        orders.values().stream().flatMap(order -> Stream.of(order.getManagerId(), order.getScheduleId())),
                        shippers.values().stream().map(ShipperDO::getCustomerServiceId))
                .filter(Objects::nonNull).distinct().toList();
        Map<Long, EmployeeDO> employees = indexById(
                waybillMapper.selectEmployeesByIds(employeeIds), EmployeeDO::getEmployeeId);
        Map<Long, MaterialCabinetDO> cabinets = indexById(
                waybillMapper.selectMaterialCabinetsByIds(listIds(orders.values(), OrderDO::getCabinetId)),
                MaterialCabinetDO::getCabinetId);

        Map<String, List<WaybillPathDO>> paths = pathMapper
                .selectPathsByWaybillIds(waybillIds.stream().map(String::valueOf).toList()).stream()
                .collect(Collectors.groupingBy(WaybillPathDO::getWaybillId));
        Map<Long, List<WaybillAttachmentVO>> contracts = waybillMapper.selectContractsByWaybillIds(waybillIds).stream()
                .collect(Collectors.groupingBy(ContractDO::getWaybillId,
                        Collectors.mapping(contract -> toAttachment(contract.getContractFile()), Collectors.toList())));
        // 收款单号和核销状态从收款单读取，关联表用于确定每张运单对应的收款单。
        List<ReceiveOrderWaybillDO> receiveLinks = waybillMapper.selectReceiveOrderWaybillsByWaybillIds(waybillIds);
        Map<Long, ReceiveOrderDO> receiveOrders = indexById(
                waybillMapper.selectReceiveOrdersByIds(listIds(receiveLinks, ReceiveOrderWaybillDO::getReceiveOrderId)),
                ReceiveOrderDO::getReceiveOrderId);
        Map<Long, List<Long>> receiveOrderIds = receiveLinks.stream()
                .collect(Collectors.groupingBy(ReceiveOrderWaybillDO::getWaybillId,
                        Collectors.mapping(ReceiveOrderWaybillDO::getReceiveOrderId, Collectors.toList())));

        return waybills.stream().map(waybill -> {
            Long waybillId = waybill.getWaybillId();
            WaybillListVO view = toWaybillListView(waybill);
            ShipperDO shipper = shippers.get(waybill.getShipperId());
            view.setShortName(value(shipper, ShipperDO::getShortName));
            view.setCustomerServiceName(value(employees.get(value(shipper, ShipperDO::getCustomerServiceId)),
                    EmployeeDO::getActualName));
            view.setDriverName(value(drivers.get(waybill.getDriverId()), DriverDO::getDriverName));
            view.setVehicleNumber(value(vehicles.get(waybill.getVehicleId()), VehicleDO::getVehicleNumber));
            view.setFleetName(value(fleets.get(waybill.getFleetId()), FleetDO::getFleetName));
            fillListOrderFields(view, orders.get(waybill.getOrderId()), employees, cabinets);
            fillListAddresses(view, paths.getOrDefault(waybillId.toString(), List.of()));
            view.setContractFile(contracts.get(waybillId));
            fillReceiveFields(view, receiveOrderIds.getOrDefault(waybillId, List.of()), receiveOrders);
            return view;
        }).toList();
    }

    /**
     * 将运单主表字段转换为列表项，并补充业务日期、回单、税额和状态。
     *
     * @param waybill 当前页的一条运单记录
     * @return 已填充运单自身字段的列表项，关联资料随后补齐
     */
    private WaybillListVO toWaybillListView(WaybillDO waybill) {
        WaybillListVO view = new WaybillListVO();
        BeanUtils.copyProperties(waybill, view, "businessDate", "receiptAttachment");
        if (waybill.getBusinessDate() != null) {
            view.setBusinessDate(waybill.getBusinessDate().toLocalDate());
        }
        if (StringUtils.hasText(waybill.getReceiptAttachment())) {
            view.setReceiptAttachment(List.of(toAttachment(waybill.getReceiptAttachment())));
        }
        view.setCreatorName(waybill.getCreateUserName());
        view.setTaxAmount(calculateTax(waybill.getReceiveAmount(), waybill.getTaxPoint()));
        view.setWaybillStatusName(waybillStatusName(waybill.getWaybillStatus()));
        // 列表以付款状态大于 0 作为已提交应付结算的判断条件。
        view.setSubmitPayFlag(waybill.getPayStatus() != null && waybill.getPayStatus() > PAY_NOT_SUBMITTED);
        return view;
    }

    /**
     * 补充订单字段、柜型和人员名称，并填充列表中的兼容字段。
     *
     * @param view 待补充的运单列表项
     * @param order 关联订单，可以为空
     * @param employees 按员工主键索引的批量查询结果
     * @param cabinets 按柜型主键索引的批量查询结果
     */
    private void fillListOrderFields(WaybillListVO view, OrderDO order, Map<Long, EmployeeDO> employees,
                                     Map<Long, MaterialCabinetDO> cabinets) {
        if (order == null) {
            return;
        }
        view.setOrderNo(order.getOrderNo());
        view.setOrderCreateUserName(order.getCreateUserName());
        view.setContainerLocation(order.getContainerLocation());
        view.setPlacingLocation(order.getPlacingLocation());
        view.setUnloadingAddress(order.getUnloadingLocation());
        view.setReturnContainerLocation(order.getReturnContainerLocation());
        view.setCabinetName(value(cabinets.get(order.getCabinetId()), MaterialCabinetDO::getCabinetName));
        String managerName = value(employees.get(order.getManagerId()), EmployeeDO::getActualName);
        view.setOrderManagerName(managerName);
        view.setSalespersonName(managerName);
        String scheduleName = value(employees.get(order.getScheduleId()), EmployeeDO::getActualName);
        view.setScheduleName(scheduleName);
        view.setDispatcherName(scheduleName);
    }

    /**
     * 填充四类展示地址，优先使用运单路径地点，缺少路径地址时使用订单地点。
     *
     * @param view 已填充订单地点的运单列表项
     * @param paths 当前运单的路径地点
     */
    private void fillListAddresses(WaybillListVO view, List<WaybillPathDO> paths) {
        view.setContainerLoadingAddress(pathAddress(paths, PICK_UP_CONTAINER, view.getContainerLocation()));
        view.setLoadingAddress(pathAddress(paths, LOAD_GOODS, view.getPlacingLocation()));
        view.setUnloadingAddress(pathAddress(paths, UNLOAD_GOODS, view.getUnloadingAddress()));
        view.setContainerReturnAddress(pathAddress(paths, RETURN_CONTAINER, view.getReturnContainerLocation()));
    }

    /**
     * 拼接指定类型的首个可用路径地址，合并重复的行政区名称。
     *
     * @param paths 已按地点类型和路径主键排序的运单路径
     * @param type 路径表的地点类型编码
     * @param fallback 无可用路径地址时使用的订单地点
     * @return 路径地址或回退地址，两者均缺失时可以为空
     */
    private String pathAddress(List<WaybillPathDO> paths, int type, String fallback) {
        return paths.stream()
                .filter(path -> Integer.valueOf(type).equals(path.getType()))
                .map(path -> Stream.of(path.getProvinceName(), path.getCityName(), path.getDistrictName(), path.getAddress())
                        .filter(StringUtils::hasText).distinct().collect(Collectors.joining()))
                .filter(StringUtils::hasText)
                .findFirst().orElse(fallback);
    }

    /**
     * 组装去重并排序的收款单号。存在关联收款单且每张都已核销时标记为已确认收款。
     *
     * @param view 待补充的运单列表项
     * @param orderIds 当前运单关联的收款单主键
     * @param receiveOrders 按收款单主键索引的批量查询结果
     */
    private void fillReceiveFields(WaybillListVO view, List<Long> orderIds, Map<Long, ReceiveOrderDO> receiveOrders) {
        List<String> numbers = orderIds.stream().map(receiveOrders::get).filter(Objects::nonNull)
                .map(ReceiveOrderDO::getReceiveOrderNumber).filter(StringUtils::hasText).distinct().sorted().toList();
        view.setReceiveOrderNumberList(numbers);
        view.setConfirmReceiveFlag(!orderIds.isEmpty() && orderIds.stream().allMatch(id ->
                Integer.valueOf(RECEIVE_VERIFIED).equals(value(receiveOrders.get(id), ReceiveOrderDO::getVerificationFlag))));
    }

    /** 将运单状态编码转换为列表文案，空值及未识别编码返回空值。 */
    private String waybillStatusName(Integer status) {
        if (status == null) {
            return null;
        }
        return switch (status) {
            case 10 -> "待接单";
            case 20 -> "运输中";
            case 30 -> "运输完成";
            case 50 -> "作废";
            default -> null;
        };
    }

    /**
     * 将一个原始附件地址转换为附件对象。提取文件名时忽略查询参数和片段。
     *
     * @param path 回单或合同的原始附件地址
     * @return 带文件名及原始访问地址的附件
     */
    private WaybillAttachmentVO toAttachment(String path) {
        WaybillAttachmentVO attachment = new WaybillAttachmentVO();
        attachment.setFileName(StringUtils.getFilename(path.split("[?#]", 2)[0]));
        attachment.setFileUrl(path);
        return attachment;
    }

    /** 提取非空主键并去重，用于构造批量查询参数。 */
    private static <T> List<Long> listIds(Collection<T> rows, Function<T, Long> id) {
        return rows.stream().map(id).filter(Objects::nonNull).distinct().toList();
    }

    /** 按唯一主键索引单表查询结果，供列表组装时查找关联记录。 */
    private static <T> Map<Long, T> indexById(List<T> rows, Function<T, Long> id) {
        return rows.stream().collect(Collectors.toMap(id, Function.identity()));
    }

    /** 读取可选关联记录的字段，记录缺失时返回空值。 */
    private static <T, V> V value(T row, Function<T, V> field) {
        return row == null ? null : field.apply(row);
    }


    /** 根据 ID 获取运单详细 */
    @Override
    public WaybillDetailVO getWaybillDetail(Long waybillId) {
        Long enterpriseId = access.requireEnterpriseId();
        WaybillDO waybill = waybillMapper.selectWaybillById(waybillId, enterpriseId);
        if (waybill == null) {
            throw new BusinessException(ResultStatus.FAIL, "运单不存在或无权访问");
        }

        WaybillDetailVO detail = new WaybillDetailVO();
        BeanUtils.copyProperties(waybill, detail, "businessDate");
        if (waybill.getBusinessDate() != null) {
            detail.setBusinessDate(waybill.getBusinessDate().toLocalDate());
        }
        detail.setTaxAmount(calculateTax(waybill.getReceiveAmount(), waybill.getTaxPoint()));
        fillRelatedFields(detail, waybill);

        detail.setPathList(pathMapper.selectPathsByWaybillId(waybillId.toString()).stream()
                .map(path -> {
                    WaybillPathVO view = new WaybillPathVO();
                    BeanUtils.copyProperties(path, view);
                    return view;
                })
                .toList());
        detail.setGoodsList(listGoods(waybillId));

        List<WaybillVoucherDO> vouchers = voucherMapper.selectPoundListVouchersByWaybillId(waybillId);
        detail.setLoadPoundListAttachment(listPoundAttachments(vouchers, LOAD_VOUCHER_TYPE));
        detail.setUnloadPoundListAttachment(listPoundAttachments(vouchers, UNLOAD_VOUCHER_TYPE));
        detail.setCostList(listPayableCosts(waybillId, enterpriseId));
        detail.setReceiveCostList(listReceiveCosts(waybillId, enterpriseId));
        return detail;
    }

    /**
     * 按关联 ID 补充详情展示信息。可选关联缺失时，对应字段留空。
     */
    private void fillRelatedFields(WaybillDetailVO detail, WaybillDO waybill) {
        if (waybill.getOrderId() != null) {
            OrderDO order = waybillMapper.selectOrderById(waybill.getOrderId());
            if (order != null) {
                fillOrderFields(detail, order);
            }
        }
        if (waybill.getShipperId() != null) {
            ShipperDO shipper = waybillMapper.selectShipperById(waybill.getShipperId());
            if (shipper != null) {
                detail.setShortName(shipper.getShortName());
            }
        }
        if (waybill.getDriverId() != null) {
            DriverDO driver = waybillMapper.selectDriverById(waybill.getDriverId());
            if (driver != null) {
                detail.setDriverName(driver.getDriverName());
                detail.setDriverTelephone(driver.getTelephone());
            }
        }
        if (waybill.getVehicleId() != null) {
            VehicleDO vehicle = waybillMapper.selectVehicleById(waybill.getVehicleId());
            if (vehicle != null) {
                detail.setVehicleNumber(vehicle.getVehicleNumber());
            }
        }
        if (waybill.getFleetId() != null) {
            FleetDO fleet = waybillMapper.selectFleetById(waybill.getFleetId());
            if (fleet != null) {
                detail.setFleetName(fleet.getFleetName());
            }
        }
    }

    /**
     * 取得订单号，并根据订单负责人 ID 补充销售姓名。
     */
    private void fillOrderFields(WaybillDetailVO detail, OrderDO order) {
        detail.setOrderNo(order.getOrderNo());
        Long managerId = order.getManagerId();
        if (managerId != null) {
            EmployeeDO manager = waybillMapper.selectEmployeeById(managerId);
            if (manager != null) {
                detail.setOrderManagerName(manager.getActualName());
            }
        }
    }

    /**
     * 将应付记录转换为详情 VO，保留已付金额和零金额项。
     */
    private List<WaybillPayableCostVO> listPayableCosts(Long waybillId, Long enterpriseId) {
        return feeMapper.selectPayableCostsByWaybillId(waybillId, enterpriseId).stream()
                .map(cost -> {
                    WaybillPayableCostVO view = new WaybillPayableCostVO();
                    BeanUtils.copyProperties(cost, view);
                    return view;
                })
                .toList();
    }

    /**
     * 将应收记录转换为详情 VO，保留明细顺序及零金额项。
     */
    private List<WaybillReceiveCostVO> listReceiveCosts(Long waybillId, Long enterpriseId) {
        return feeMapper.selectReceiveCostsByWaybillId(waybillId, enterpriseId).stream()
                .map(cost -> {
                    WaybillReceiveCostVO view = new WaybillReceiveCostVO();
                    BeanUtils.copyProperties(cost, view);
                    return view;
                })
                .toList();
    }

    /**
     * 组装货物表直接提供的展示字段，保留明细查询顺序。
     */
    private List<WaybillGoodsVO> listGoods(Long waybillId) {
        return waybillMapper.selectGoodsByWaybillId(waybillId).stream()
                .map(item -> {
                    WaybillGoodsVO view = new WaybillGoodsVO();
                    BeanUtils.copyProperties(item, view);
                    return view;
                })
                .toList();
    }

    /**
     * 按装货或卸货类型组装磅单附件，文件名取路径末段，文件地址保留原值。
     */
    private List<WaybillAttachmentVO> listPoundAttachments(List<WaybillVoucherDO> vouchers, int type) {
        return vouchers.stream()
                .filter(voucher -> Integer.valueOf(type).equals(voucher.getType()))
                .map(WaybillVoucherDO::getPoundListAttachment)
                .filter(StringUtils::hasText)
                .map(path -> {
                    WaybillAttachmentVO attachment = new WaybillAttachmentVO();
                    attachment.setFileName(StringUtils.getFilename(path));
                    attachment.setFileUrl(path);
                    return attachment;
                })
                .toList();
    }

    /**
     * 按含税应收额反算税金，结果以 HALF_UP 保留两位小数。
     *
     * @param receiveAmount 含税应收金额
     * @param taxPoint 百分数形式的税点，例如 9 代表 9%
     * @return 税额。金额或税点缺失，或分母非正时返回 {@code null}
     */
    private BigDecimal calculateTax(BigDecimal receiveAmount, BigDecimal taxPoint) {
        if (receiveAmount == null || taxPoint == null) {
            return null;
        }
        BigDecimal denominator = PERCENT_BASE.add(taxPoint);
        if (denominator.signum() <= 0) {
            return null;
        }
        return receiveAmount.multiply(taxPoint).divide(denominator, 2, RoundingMode.HALF_UP);
    }

    /* ===== 以下为作废运单（运单管理14，w）===== */

    private static final int WAYBILL_CANCELLED = 50;
    
    // 审核状态
    private static final int AUDIT_WAIT = 1;
    
    // 允许作废的运单状态
    private static final List<Integer> ALLOWED_CANCEL_STATUSES = List.of(10, 20, 30);

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void modifyCancelStatus(Long waybillId) {
        var locked = operationSupport.lockOrderAndWaybill(waybillId);
        UserDTO user = locked.user();
        WaybillDO waybill = locked.waybill();
        
        if (waybill.getWaybillStatus() != null && waybill.getWaybillStatus() == WAYBILL_CANCELLED) 
            throw business("运单已作废");
        if (Boolean.TRUE.equals(waybill.getSubmitReceiveFlag())) 
            throw business("运单已提交应收核算，无法作废");

        List<PayOrderDO> active = feeMapper.selectActivePayOrdersForUpdate(waybillId, user.getEnterpriseId());
        if (active == null) throw business("读取有效付款申请失败");
        if (!active.isEmpty()) throw business("存在有效付款记录，无法作废");

        Integer expectedStatus = waybill.getWaybillStatus();
        if (expectedStatus == null || !ALLOWED_CANCEL_STATUSES.contains(expectedStatus)) {
            throw business("运单状态无效或当前不允许作废");
        }
        
        Long flowId = waybill.getFlowInstanceId();
        if (waybill.getAuditStatus() != null && waybill.getAuditStatus() == AUDIT_WAIT && flowId != null) {
            if (flowId <= 0) throw business("运单审批流程实例无效，暂不能作废");
            
            // 只有启用审批时才需要撤销审批流程
            if (workflowEnabled) {
                cancelApproval(flowId, user.getEnterpriseId(), locked.operatorId());
            }
        }

        if (waybillMapper.updateCancelStatus(waybillId, user.getEnterpriseId(), expectedStatus) != 1) {
            throw business("运单状态已变化，请刷新后重试");
        }
        recalculateOrderSchedule(waybill.getOrderId(), user.getEnterpriseId());
    }

    /** 
     * 对接预留：仅待审批且有实例的运单需要撤销审批
     * <p>
     * 当workflow.enabled=true时调用此方法撤销审批流程。
     * </p>
     * 
     * @param flowInstanceId 审批流程实例ID
     * @param enterpriseId 企业ID
     * @param operatorId 操作人ID
     */
    protected void cancelApproval(Long flowInstanceId, Long enterpriseId, Long operatorId) {
        // TODO 替换为团队真实审批撤销接口调用
        // 注意：此方法只在workflow.enabled=true时被调用
        throw new BusinessException(ResultStatus.API_UN_IMPL, 
                "审批撤销服务尚未接入，请配置workflow.enabled=false跳过审批环节");
    }

    /** 按参考项目剩余分配量重算；当前读避免先前快照漏掉其他已提交的作废。 */
    protected void recalculateOrderSchedule(Long orderId, Long enterpriseId) {
        List<OrderGoodsDO> goods = waybillMapper.selectOrderGoodsForUpdate(orderId, enterpriseId);
        List<WaybillGoodsDO> allocated = waybillMapper.selectAllocatedGoodsForUpdate(orderId, enterpriseId);
        if (goods == null || goods.isEmpty() || allocated == null) throw business("订单货物缺失，无法重算分配状态");
        Map<Long, OrderGoodsDO> byId = new HashMap<>();
        BigDecimal remaining = BigDecimal.ZERO;
        for (OrderGoodsDO item : goods) {
            if (item.getOrderGoodsId() == null || item.getGoodsQuantity() == null || item.getGoodsQuantity().signum() < 0
                    || item.getGoodsUnit() == null
                    || byId.put(item.getOrderGoodsId(), item) != null) throw business("订单货物数量或明细ID无效");
            remaining = remaining.add(item.getGoodsQuantity());
        }
        for (WaybillGoodsDO item : allocated) {
            OrderGoodsDO source = byId.get(item.getOrderGoodsId());
            if (source == null || item.getGoodsQuantity() == null || item.getGoodsQuantity().signum() < 0
                    || !Objects.equals(source.getGoodsUnit(), item.getGoodsUnit())) {
                throw business("有效运单货物归属、数量或单位不一致");
            }
            remaining = remaining.subtract(item.getGoodsQuantity());
        }
        // 与参考一致：剩余量>0只清分配标记，不擅自把已完成订单退回运输中。
        if (waybillMapper.updateOrderSchedule(orderId, enterpriseId, remaining.signum() <= 0) != 1) {
            throw business("订单分配状态更新失败");
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void updateLeadSealAndContainerNumber(WaybillLeadSealContainerUpdateDTO dto) {
        WaybillDO waybill = access.lockWaybill(dto.getWaybillId());
        if (Objects.equals(waybill.getWaybillStatus(), 50)) { // 50=作废
            throw new BusinessException(ResultStatus.FAIL, "作废运单不能修改箱号和铅封号");
        }
        if (Boolean.TRUE.equals(waybill.getSubmitReceiveFlag())) {
            throw new BusinessException(ResultStatus.FAIL, "运单已提交应收核算，无法更新箱号和铅封号");
        }
        OrderDO order = waybillMapper.selectOrderForCreate(waybill.getOrderId(), waybill.getEnterpriseId());
        if (order == null || !Objects.equals(order.getBusinessTypeCode(), OrderConstants.BUSINESS_TYPE_CONTAINER)) {
            throw new BusinessException(ResultStatus.FAIL, "非集装箱业务不能更新箱号和铅封号");
        }
        WaybillAccessSupport.requireUpdated(waybillMapper.updateLeadSealContainer(
                dto.getWaybillId(), waybill.getEnterpriseId(),
                dto.getContainerNumber(), dto.getLeadSealNumber()));
    }

    @Override
    public void exportWaybill(WaybillExportQuery query, HttpServletResponse response) {
        query.setEnterpriseId(access.requireEnterpriseId());
        List<WaybillExportVO> exportList = waybillMapper.selectExportList(query);
        try {
            excelComponent.export("运单", response.getOutputStream(), WaybillExportVO.class, exportList);
        } catch (IOException e) {
            throw new BusinessException(ResultStatus.SERVER_ERROR, "导出运单失败，请稍后重试");
        }
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addWaybillContract(WaybillContractCreateDTO dto) {
        // 锁行 + 企业隔离 + 存在校验（运单模块标准姿势）
        WaybillDO waybill = access.lockWaybill(dto.getWaybillId());
        if (Objects.equals(waybill.getWaybillStatus(), 50)) { // 50=作废
            throw new BusinessException(ResultStatus.FAIL, "作废运单不能生成合同");
        }
        // 防重复：同企业同运单已存在非作废合同（状态2=已作废）时拒绝，与参考项目口径一致
        Long existing = contractMapper.selectCount(new LambdaQueryWrapper<ContractDO>()
                .eq(ContractDO::getEnterpriseId, waybill.getEnterpriseId())
                .eq(ContractDO::getWaybillId, dto.getWaybillId())
                .ne(ContractDO::getStatus, 2));
        if (existing != null && existing > 0) {
            throw new BusinessException(ResultStatus.FAIL, "此运单已创建过合同，请勿重复创建");
        }
        OrderDO order = waybillMapper.selectOrderForCreate(waybill.getOrderId(), waybill.getEnterpriseId());
        if (order == null) {
            throw new BusinessException(ResultStatus.FAIL, "运单关联订单不存在");
        }
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || Convert.toLong(user.getId()) == null) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "请先登录");
        }

        ContractDO contract = new ContractDO();
        contract.setEnterpriseId(waybill.getEnterpriseId());
        // 合同编号：服务端生成（t_serial_number id=6，HT[yyyy][mm][dd][nnnn]），与参考项目一致
        contract.setContractCode(generateSerialNumber(CONTRACT_SERIAL_NUMBER_ID, "合同编号规则不存在，请联系管理员"));
        contract.setContractName(dto.getContractName());
        contract.setContractType(dto.getContractType());
        contract.setExpirationDate(dto.getExpirationDate());
        contract.setTemplateId(dto.getTemplateId());
        contract.setSignType(dto.getSignType());
        contract.setContractFile(dto.getContractFile());
        // 运单号、订单号由运单带出
        contract.setWaybillId(waybill.getWaybillId());
        contract.setWaybillNumber(waybill.getWaybillNumber());
        contract.setOrderId(order.getOrderId());
        contract.setOrderNo(order.getOrderNo());
        // 合同负责人由运单带出：订单负责人
        contract.setResponsibleUserId(order.getManagerId());
        // 签署人按运单结算类型带出（与参考项目一致）：20=车队结算→车队，否则司机结算→司机
        if (Objects.equals(waybill.getSettleType(), 20)) {
            if (waybill.getFleetId() == null) {
                throw new BusinessException(ResultStatus.FAIL, "运单为车队结算但未关联车队，无法生成合同");
            }
            contract.setSignerType("车队");
            contract.setSignerBelongId(waybill.getFleetId());
        } else {
            if (waybill.getDriverId() == null) {
                throw new BusinessException(ResultStatus.FAIL, "运单未关联司机，无法生成合同");
            }
            contract.setSignerType("司机");
            contract.setSignerBelongId(waybill.getDriverId());
        }
        // 状态沿用合同模块语义：线上签约=0待签署（电子签流程后续回传 onlineContractId）；线下签约录入即=1已签署
        contract.setStatus(Integer.valueOf(1).equals(dto.getSignType()) ? 0 : 1);
        contract.setRemark(dto.getRemark());
        contract.setCreateUserId(Convert.toLong(user.getId()));
        contract.setUpdateUserId(Convert.toLong(user.getId()));
        contract.setDeletedFlag(0);
        contractMapper.insert(contract);
        return contract.getContractId();
    }

    private static BusinessException business(String message) {
        return new BusinessException(ResultStatus.FAIL, message);
    }
}
