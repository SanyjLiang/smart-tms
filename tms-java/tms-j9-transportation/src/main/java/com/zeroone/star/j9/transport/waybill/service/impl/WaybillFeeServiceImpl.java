package com.zeroone.star.j9.transport.waybill.service.impl;

import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.enums.ResultStatus;
import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.zeroone.star.j9.transport.order.entity.OrderDO;
import com.zeroone.star.j9.transport.waybill.entity.PayOrderCostDO;
import com.zeroone.star.j9.transport.waybill.entity.PayOrderDO;
import com.zeroone.star.j9.transport.waybill.entity.PayOrderReceiveDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillCostDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillReceiveCostDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillFeeMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import com.zeroone.star.j9.transport.waybill.service.WaybillFeeService;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillOperationSupport;
import com.zeroone.star.project.dto.j9.waybill.WaybillCashSettleDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillCostDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillCostItemDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillOilCardSettleDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillReceiveCostItemDTO;
import com.zeroone.star.project.components.user.UserDTO;
import lombok.RequiredArgsConstructor;
import org.springframework.beans.factory.annotation.Value;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillAccessSupport;
import org.springframework.beans.BeanUtils;
import com.zeroone.star.project.query.j9.waybill.WaybillPageQuery;
import com.zeroone.star.project.vo.j9.waybill.WaybillReceiveCostVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillPayableCostVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillFeeStatisticsVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillFeeDetailVO;
import com.zeroone.star.j9.transport.waybill.entity.DriverDO;
import com.zeroone.star.j9.transport.waybill.entity.FleetDO;
import com.zeroone.star.j9.transport.waybill.entity.ShipperDO;
import com.zeroone.star.j9.transport.waybill.entity.VehicleDO;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.transaction.support.TransactionSynchronizationManager;

import java.math.BigDecimal;
import java.math.RoundingMode;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Objects;
import java.util.Set;
import java.util.concurrent.ThreadLocalRandom;
import java.util.regex.Pattern;

/** 运单费用修改及现金/油卡结算申请业务。 */
@Service
@RequiredArgsConstructor
public class WaybillFeeServiceImpl implements WaybillFeeService {

    // 付款类型
    private static final int CASH_TYPE = 0;
    private static final int OIL_CARD_TYPE = 10;
    
    // 费用类别
    private static final int OIL_CARD_CATEGORY = 15;
    private static final Set<Integer> KNOWN_COST_CATEGORIES = Set.of(1, 10, 15, 100);
    
    // 审核与状态
    private static final int AUDIT_PASSED = 3;
    private static final int ORDER_CANCELLED = 70;
    private static final int WAYBILL_CANCELLED = 50;
    
    // 结算对象类型
    private static final int SETTLE_DRIVER = 10;
    private static final int SETTLE_FLEET = 20;
    
    // 付款状态
    private static final int PAY_NO = 10;
    
    // 批次大小
    private static final int SNAPSHOT_BATCH_SIZE = 200;
    
    // 金额精度
    private static final BigDecimal DECIMAL_MAX = new BigDecimal("9999999999999999.9999");

    private final WaybillFeeMapper feeMapper;
    private final WaybillMapper waybillMapper;
    private final WaybillAccessSupport access;
    private final WaybillOperationSupport operationSupport;
    
    /** 是否启用审批流程（从配置文件读取） */
    @Value("${workflow.enabled:false}")
    private boolean workflowEnabled;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void modifyCost(WaybillCostDTO dto) {
        if (dto.getWaybillId() == null) throw business("运单ID不能为空");
        var locked = operationSupport.lockOrderAndWaybill(dto.getWaybillId());
        UserDTO user = locked.user();
        WaybillDO waybill = locked.waybill();
        OrderDO order = locked.order();
        requireNotCancelled(waybill);
        if (order.getStatus() != null && order.getStatus() == ORDER_CANCELLED) 
            throw business("关联订单已取消，不能修改费用");
        if (waybill.getAuditStatus() == null || waybill.getAuditStatus() != AUDIT_PASSED) 
            throw business("运单尚未审核通过，不能修改费用");

        // 四个写入口统一按订单、运单、申请、费用顺序加锁。
        List<PayOrderDO> activeOrders = feeMapper.selectActivePayOrdersForUpdate(waybill.getWaybillId(), user.getEnterpriseId());
        if (activeOrders == null) throw business("读取有效付款申请失败");
        List<WaybillCostDO> storedPayable = feeMapper.selectPayableCostsForUpdate(waybill.getWaybillId(), user.getEnterpriseId());
        List<WaybillReceiveCostDO> storedReceive = feeMapper.selectReceiveCostsForUpdate(waybill.getWaybillId(), user.getEnterpriseId());
        if (storedPayable == null || storedReceive == null) {
            throw business("读取费用明细失败");
        }

        Map<Long, WaybillCostDO> payableById = uniquePayable(storedPayable);
        Map<Long, WaybillReceiveCostDO> receiveById = uniqueReceive(storedReceive);
        List<WaybillCostDO> payableUpdates = preparePayableUpdates(dto.getCostItemList(), payableById);
        List<WaybillReceiveCostDO> receiveUpdates = prepareReceiveUpdates(dto.getReceiveCostItemList(), receiveById);
        validateAmountsNotLocked(payableUpdates, payableById, activeOrders, waybill);

        applyUpdates(payableById, payableUpdates);
        applyReceiveUpdates(receiveById, receiveUpdates);
        WaybillDO totals = new WaybillDO();
        totals.setWaybillId(waybill.getWaybillId());
        summarize(storedPayable, storedReceive, totals);
        BigDecimal taxPoint = order.getTaxPoint();
        if (taxPoint == null || taxPoint.signum() < 0 || taxPoint.compareTo(new BigDecimal("100")) > 0) {
            throw business("订单税点缺失或超出有效范围");
        }
        BigDecimal taxAmount = totals.getReceiveAmount()
                .divide(new BigDecimal("100").add(taxPoint), 10, RoundingMode.HALF_UP)
                .multiply(taxPoint).setScale(2, RoundingMode.HALF_UP);
        BigDecimal profit = totals.getReceiveAmount().subtract(totals.getPayableAmount())
                .subtract(taxAmount).setScale(2, RoundingMode.HALF_UP);

        totals.setProfitAmount(profit);

        if (!payableUpdates.isEmpty()) {
            int updated = feeMapper.updatePayableCosts(waybill.getWaybillId(), user.getEnterpriseId(), payableUpdates);
            if (updated != payableUpdates.size()) throw business("应付费用数据已变化，请刷新后重试");
        }
        if (!receiveUpdates.isEmpty()) {
            int updated = feeMapper.updateReceiveCosts(waybill.getWaybillId(), user.getEnterpriseId(), receiveUpdates);
            if (updated != receiveUpdates.size()) throw business("应收费用数据已变化，请刷新后重试");
        }
        if (!sameCostSummary(waybill, totals) && waybillMapper.updateCostSummary(totals, user.getEnterpriseId()) != 1) {
            throw business("运单费用汇总未更新，请刷新后重试");
        }
    }

    private static boolean sameCostSummary(WaybillDO stored, WaybillDO calculated) {
        return sameAmount(stored.getReceiveAmount(), calculated.getReceiveAmount())
                && sameAmount(stored.getPayableAmount(), calculated.getPayableAmount())
                && sameAmount(stored.getPayableCashAmount(), calculated.getPayableCashAmount())
                && sameAmount(stored.getPayableOilCardAmount(), calculated.getPayableOilCardAmount())
                && sameAmount(stored.getProfitAmount(), calculated.getProfitAmount());
    }

    private static boolean sameAmount(BigDecimal stored, BigDecimal calculated) {
        return stored != null && stored.compareTo(calculated) == 0;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void addCashSettlement(WaybillCashSettleDTO dto) {
        if (dto.getWaybillId() == null || dto.getBankId() == null) 
            throw business("现金结算申请参数不完整");
        createSettlement(dto.getWaybillId(), CASH_TYPE, dto.getBankId(), null, dto.getRemark());
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void addOilCardSettlement(WaybillOilCardSettleDTO dto) {
        if (dto.getWaybillId() == null || dto.getOilCardId() == null) 
            throw business("油卡申请参数不完整");
        createSettlement(dto.getWaybillId(), OIL_CARD_TYPE, null, dto.getOilCardId(), dto.getRemark());
    }

    private void createSettlement(Long waybillId, int type, Long bankId, Long oilCardId,
                                  String remark) {
        var locked = operationSupport.lockOrderAndWaybill(waybillId);
        UserDTO user = locked.user();
        WaybillDO waybill = locked.waybill();
        if (locked.order().getStatus() != null && locked.order().getStatus() == ORDER_CANCELLED) 
            throw business("关联订单已取消，不能提交结算申请");
        requireNotCancelled(waybill);
        if (waybill.getAuditStatus() == null || waybill.getAuditStatus() != AUDIT_PASSED) 
            throw business("运单尚未审核通过，不能提交结算申请");

        // 只取规则锁，不分配流水；必须早于空申请查询的间隙锁，避免不同订单首次申请死锁。
        feeMapper.selectPayNumberRuleForUpdate("付款单号");

        PayStatus status = requireSettlementStatus(waybill, type, user.getEnterpriseId());
        List<WaybillCostDO> selected = loadSettlementCosts(waybillId, type, user.getEnterpriseId());
        BigDecimal total = sum(selected.stream().map(WaybillCostDO::getCostAmount).toList(), "结算申请金额");
        validateSnapshotFieldLengths(selected);
        if (remark != null && remark.length() > 2000) throw business("申请备注长度不能超过2000");

        PayOrderReceiveDO receive = selectSettlementAccount(waybill, type, bankId, oilCardId, user.getEnterpriseId());
        PayOrderDO order = savePayOrder(waybillId, type, oilCardId, remark, total, user, locked.operatorId());
        saveSettlementDetails(order.getPayOrderId(), selected, receive, user.getEnterpriseId());
        submitApprovalAndUpdatePayStatus(order, status, user, locked.operatorId());
    }

    /** 取得申请当前读并检查重复申请与运单标记，调用前已锁定订单、运单及单号规则。 */
    private PayStatus requireSettlementStatus(WaybillDO waybill, int type, Long enterpriseId) {
        Long waybillId = waybill.getWaybillId();
        List<PayOrderDO> active = feeMapper.selectActivePayOrdersForUpdate(waybillId, enterpriseId);
        if (active == null) throw business("读取有效付款申请失败");
        PayStatus existingStatus = derivePayStatus(active);
        if (!Objects.equals(waybill.getCashPayStatus(), existingStatus.cash())
                || !Objects.equals(waybill.getOilCardPayStatus(), existingStatus.oilCard())) {
            throw business("付款单与运单结算状态不一致，请先核查数据");
        }
        if (active.stream().anyMatch(order -> Objects.equals(order.getPayOrderType(), type))) {
            throw business(type == CASH_TYPE ? "该运单已有有效现金结算申请" : "该运单已有有效油卡申请");
        }
        return existingStatus;
    }

    private List<WaybillCostDO> loadSettlementCosts(Long waybillId, int type, Long enterpriseId) {
        List<WaybillCostDO> allCosts = feeMapper.selectPayableCostsForUpdate(waybillId, enterpriseId);
        if (allCosts == null) throw business("读取应付费用失败");
        uniquePayable(allCosts);
        List<WaybillCostDO> selected = new ArrayList<>();
        for (WaybillCostDO cost : allCosts) {
            int category = requireCategory(cost.getCostItemCategory());
            boolean matches = type == OIL_CARD_TYPE ? category == OIL_CARD_CATEGORY : category != OIL_CARD_CATEGORY;
            if (matches && cost.getCostAmount().signum() > 0) {
                if (cost.getPaidCostAmount().signum() > 0) {
                    throw business("该类别费用已有支付记录，不能重复申请全额结算");
                }
                selected.add(cost);
            }
        }
        if (selected.isEmpty()) throw business(type == CASH_TYPE ? "暂无可申请的现金应付费用" : "暂无可申请的油卡应付费用");
        return selected;
    }

    private PayOrderReceiveDO selectSettlementAccount(WaybillDO waybill, int type, Long bankId,
                                                      Long oilCardId, Long enterpriseId) {
        Long waybillId = waybill.getWaybillId();
        PayOrderReceiveDO receive = null;
        if (type == CASH_TYPE) {
            if (waybill.getSettleType() != null && waybill.getSettleType() == SETTLE_DRIVER) {
                receive = feeMapper.selectDriverBank(waybillId, enterpriseId, bankId);
            } else if (waybill.getSettleType() != null && waybill.getSettleType() == SETTLE_FLEET) {
                receive = feeMapper.selectFleetBank(waybillId, enterpriseId, bankId);
            } else {
                throw business("运单结算对象类型无效");
            }
            if (receive == null || !hasText(receive.getReceiveBankName())
                    || !hasText(receive.getReceiveAccountName()) || !hasText(receive.getReceiveBankAccount())) {
                throw business("银行卡不存在、不可用或不属于该结算对象");
            }
        } else if (feeMapper.selectUsableOilCardForUpdate(oilCardId, enterpriseId) == null) {
            throw business("油卡不存在、不可用或不属于当前企业");
        }
        return receive;
    }

    private PayOrderDO savePayOrder(Long waybillId, int type, Long oilCardId, String remark,
                                    BigDecimal total, UserDTO user, long operatorId) {
        String number = generatePayOrderNumber();
        if (!hasText(number) || number.length() > 100) throw business("付款单号生成失败");
        long payOrderId = IdWorker.getId();
        PayOrderDO order = new PayOrderDO();
        order.setPayOrderId(payOrderId);
        order.setPayOrderNumber(number);
        order.setWaybillId(waybillId);
        order.setPayOrderType(type);
        order.setOilCardId(oilCardId);
        order.setPayableTotalAmount(total);
        order.setPaidTotalAmount(BigDecimal.ZERO);
        order.setAuditStatus(1);
        order.setPayOrderStatus(PAY_NO);
        order.setVerificationFlag(0);
        order.setRemark(remark);
        order.setCreateUserId(operatorId);
        order.setCreateUserName(user.getUsername());
        if (feeMapper.insertPayOrder(order, user.getEnterpriseId()) != 1) throw business("付款申请单创建失败");
        return order;
    }

    /** 主单、全部费用批次与银行快照共用外层Service事务。 */
    private void saveSettlementDetails(Long payOrderId, List<WaybillCostDO> selected,
                                       PayOrderReceiveDO receive, Long enterpriseId) {
        List<PayOrderCostDO> snapshots = new ArrayList<>(selected.size());
        for (WaybillCostDO source : selected) {
            PayOrderCostDO snapshot = new PayOrderCostDO();
            snapshot.setPayOrderCostId(IdWorker.getId());
            snapshot.setPayOrderId(payOrderId);
            snapshot.setWaybillCostId(source.getWaybillCostId());
            snapshots.add(snapshot);
        }
        for (int offset = 0; offset < snapshots.size(); offset += SNAPSHOT_BATCH_SIZE) {
            List<PayOrderCostDO> batch = snapshots.subList(offset, Math.min(offset + SNAPSHOT_BATCH_SIZE, snapshots.size()));
            if (feeMapper.insertPayOrderCosts(payOrderId, batch, enterpriseId) != batch.size()) {
                throw business("付款费用快照写入不完整");
            }
        }
        if (receive != null) {
            receive.setPayOrderReceiveId(IdWorker.getId());
            receive.setPayOrderId(payOrderId);
            if (feeMapper.insertPayOrderReceive(receive, enterpriseId) != 1) throw business("收款银行快照写入失败");
        }
    }

    private void submitApprovalAndUpdatePayStatus(PayOrderDO order, PayStatus status, UserDTO user, long operatorId) {
        Long payOrderId = order.getPayOrderId();
        Long waybillId = order.getWaybillId();
        int type = order.getPayOrderType();
        Long flowId = null;
        try {
            // 判断是否启用审批流程
            if (workflowEnabled) {
                // 启用审批：调用真实审批服务
                flowId = startPayOrderApproval(payOrderId, order.getPayOrderNumber(), type, user.getEnterpriseId(), operatorId, order.getRemark());
                if (flowId == null || flowId <= 0) throw business("审批流程未返回有效实例");
                if (feeMapper.updateFlowInstanceId(payOrderId, user.getEnterpriseId(), flowId) != 1) {
                    throw business("审批实例回填失败");
                }
            } else {
                // 未启用审批：跳过审批环节，申请单保持待审核状态（audit_status=1）
                // 不回填流程实例ID（flow_instance_id保持为null）
                // 注意：这不代表自动通过审核，只是暂不启动审批流程
            }
            
            // 更新运单付款状态（无论是否启用审批都需要执行）
            WaybillDO statusUpdate = new WaybillDO();
            statusUpdate.setWaybillId(waybillId);
            int cashStatus = type == CASH_TYPE ? PAY_NO : status.cash();
            int oilCardStatus = type == OIL_CARD_TYPE ? PAY_NO : status.oilCard();
            statusUpdate.setCashPayStatus(cashStatus);
            statusUpdate.setOilCardPayStatus(oilCardStatus);
            statusUpdate.setPayStatus(deriveOverall(cashStatus, oilCardStatus));
            if (waybillMapper.updatePayStatus(statusUpdate, user.getEnterpriseId()) != 1) {
                throw business("运单结算状态更新失败");
            }
        } catch (RuntimeException failure) {
            try {
                // 只有启用审批且flowId有效时才需要补偿撤销
                if (workflowEnabled && flowId != null && flowId > 0) {
                    cancelApproval(flowId, user.getEnterpriseId(), operatorId);
                }
            } catch (RuntimeException compensationFailure) {
                failure.addSuppressed(compensationFailure);
            }
            throw failure;
        }
    }

    /** 当前结算事务内锁定付款规则并生成单号，不使用订单或旧充值弹窗的规则。 */
    protected String generatePayOrderNumber() {
        if (!TransactionSynchronizationManager.isActualTransactionActive()) throw business("付款单号必须在结算事务内生成");
        Map<String, Object> rule = feeMapper.selectPayNumberRuleForUpdate("付款单号");
        if (rule == null) throw business("未配置付款单号规则");
        long ruleId = numberValue(rule.get("serialNumberId"));
        long initial = numberValue(rule.get("initNumber"));
        long stepRange = numberValue(rule.get("stepRandomRange"));
        if (ruleId <= 0 || initial <= 0 || stepRange < 1 || stepRange > Integer.MAX_VALUE) throw business("付款单号初始值或步长配置无效");
        LocalDateTime now = LocalDateTime.now().withNano(0);
        LocalDate today = now.toLocalDate();
        String type = Objects.toString(rule.get("ruleType"), "").toLowerCase(Locale.ROOT);
        String format = Objects.toString(rule.get("format"), "");
        // 周期重置必须有对应日期位，避免跨周期生成同一单号。
        if (!Set.of("none", "year", "month", "day").contains(type)
                || (!type.equals("none") && !format.contains("[yyyy]"))
                || (Set.of("month", "day").contains(type) && !format.contains("[mm]"))
                || (type.equals("day") && !format.contains("[dd]"))) throw business("付款单号周期与日期格式不匹配");
        Object time = rule.get("lastTime");
        LocalDateTime lastTime = time instanceof LocalDateTime value ? value
                : time instanceof java.sql.Timestamp timestamp ? timestamp.toLocalDateTime() : null;
        if (time != null && lastTime == null) throw business("付款流水时间格式无效");
        if (lastTime != null && lastTime.isAfter(now)) throw business("付款流水时间晚于当前时间，请核查时钟");
        boolean samePeriod = type.equals("none") || lastTime != null && switch (type) {
            case "year" -> lastTime.getYear() == now.getYear();
            case "month" -> lastTime.getYear() == now.getYear() && lastTime.getMonth() == now.getMonth();
            case "day" -> lastTime.toLocalDate().equals(today);
            default -> false;
        };
        long current = initial - 1;
        if (samePeriod && rule.get("lastNumber") != null) {
            current = numberValue(rule.get("lastNumber"));
            if (current < initial - 1) throw business("付款流水值小于初始值");
        }
        List<Map<String, Object>> records = feeMapper.selectPayNumberRecordsForUpdate(ruleId, today);
        if (records == null || records.size() > 1) throw business("付款单号当天流水重复或读取失败");
        if (!records.isEmpty()) {
            long recorded = numberValue(records.get(0).get("lastNumber"));
            if (recorded < initial - 1) throw business("付款流水记录值无效");
            current = Math.max(current, recorded);
        }
        long next;
        try {
            next = current == initial - 1 ? initial
                    : Math.addExact(current, ThreadLocalRandom.current().nextLong(1, stepRange + 1));
        } catch (ArithmeticException overflow) {
            throw business("付款单号流水已超出有效范围");
        }
        var matcher = Pattern.compile("\\[n{1,18}]").matcher(format);
        if (!matcher.find()) throw business("付款单号格式缺少流水占位符");
        String token = matcher.group();
        if (matcher.find()) throw business("付款单号格式包含重复流水占位符");
        String number = format.replace("[yyyy]", now.format(DateTimeFormatter.ofPattern("yyyy")))
                .replace("[yy]", now.format(DateTimeFormatter.ofPattern("yy")))
                .replace("[mm]", now.format(DateTimeFormatter.ofPattern("MM")))
                .replace("[dd]", now.format(DateTimeFormatter.ofPattern("dd")))
                .replace(token, String.format(Locale.ROOT, "%0" + (token.length() - 2) + "d", next));
        if (number.contains("[") || number.contains("]") || number.length() > 100) throw business("付款单号格式无效或长度超限");
        if (feeMapper.countPayOrderNumber(number) != 0) throw business("付款单号与已有申请重复，请核查流水规则");
        int written = records.isEmpty() ? feeMapper.insertPayNumberRecord(ruleId, today, next, now)
                : feeMapper.updatePayNumberRecord(ruleId, today, next, now);
        if (written != 1 || feeMapper.updatePayNumberRule(ruleId, next, now) != 1) throw business("付款单号流水更新失败");
        return number;
    }

    private static long numberValue(Object value) {
        try {
            return new BigDecimal(Objects.toString(value, "")).longValueExact();
        } catch (RuntimeException invalid) {
            throw business("付款单号数值配置无效");
        }
    }

    /** 
     * 对接预留：发起真实付款申请审批
     * <p>
     * 当workflow.enabled=true时调用此方法启动审批流程。
     * 测试环境可覆盖此方法模拟审批，生产环境不返回模拟实例。
     * </p>
     * 
     * @param payOrderId 付款申请单ID
     * @param payOrderNumber 付款申请单号
     * @param payOrderType 付款类型（0现金/10油卡）
     * @param enterpriseId 企业ID
     * @param operatorId 操作人ID
     * @param remark 申请备注
     * @return 审批流程实例ID
     */
    protected Long startPayOrderApproval(Long payOrderId, String payOrderNumber, Integer payOrderType,
                                        Long enterpriseId, Long operatorId, String remark) {
        // TODO 替换为团队真实审批接口调用
        // 参考流程编码：现金使用PAY_AUDIT，油卡使用OIL_CARD_AUDIT
        // 注意：此方法只在workflow.enabled=true时被调用
        throw new BusinessException(ResultStatus.API_UN_IMPL, 
                "审批服务尚未接入，请配置workflow.enabled=false跳过审批环节");
    }

    /** 
     * 对接预留：申请后续步骤失败时撤销真实审批
     * <p>
     * 当workflow.enabled=true且审批启动成功后，如果后续步骤失败需要撤销审批。
     * </p>
     * 
     * @param flowInstanceId 审批流程实例ID
     * @param enterpriseId 企业ID
     * @param operatorId 操作人ID
     */
    protected void cancelApproval(Long flowInstanceId, Long enterpriseId, Long operatorId) {
        // TODO 替换为团队真实审批撤销接口调用
        throw new BusinessException(ResultStatus.API_UN_IMPL, "审批撤销服务尚未接入");
    }

    private static Map<Long, WaybillCostDO> uniquePayable(List<WaybillCostDO> costs) {
        Map<Long, WaybillCostDO> result = new HashMap<>();
        for (WaybillCostDO cost : costs) {
            if (cost.getWaybillCostId() == null || result.put(cost.getWaybillCostId(), cost) != null) throw business("应付费用明细存在重复或无效ID");
            requireCategory(cost.getCostItemCategory());
            if (cost.getCostAmount() == null || cost.getCostAmount().signum() < 0
                    || cost.getPaidCostAmount() == null || cost.getPaidCostAmount().signum() < 0
                    || cost.getPaidCostAmount().compareTo(cost.getCostAmount()) > 0) {
                throw business("数据库应付费用或已支付金额无效");
            }
            validatePrecision(cost.getCostAmount(), "应付费用");
        }
        return result;
    }

    private static Map<Long, WaybillReceiveCostDO> uniqueReceive(List<WaybillReceiveCostDO> costs) {
        Map<Long, WaybillReceiveCostDO> result = new HashMap<>();
        for (WaybillReceiveCostDO cost : costs) {
            if (cost.getWaybillReceiveCostId() == null || result.put(cost.getWaybillReceiveCostId(), cost) != null) throw business("应收费用明细存在重复或无效ID");
            if (cost.getCostAmount() == null || cost.getCostAmount().signum() < 0) throw business("数据库应收费用金额无效");
            validatePrecision(cost.getCostAmount(), "应收费用");
        }
        return result;
    }

    private static List<WaybillCostDO> preparePayableUpdates(List<WaybillCostItemDTO> items, Map<Long, WaybillCostDO> stored) {
        Set<Long> seen = new HashSet<>();
        List<WaybillCostDO> updates = new ArrayList<>();
        for (WaybillCostItemDTO item : items) {
            if (item == null || item.getWaybillCostId() == null || item.getWaybillCostId() <= 0) throw business("应付费用明细参数不完整");
            requireInputAmount(item.getCostAmount(), item.getRemark());
            if (!seen.add(item.getWaybillCostId())) throw business("应付费用明细ID重复");
            WaybillCostDO current = stored.get(item.getWaybillCostId());
            if (current == null) throw business("应付费用明细不存在或不属于该运单");
            if (item.getCostAmount().compareTo(current.getCostAmount()) != 0
                    || !Objects.equals(item.getRemark(), current.getRemark())) {
                WaybillCostDO update = new WaybillCostDO();
                update.setWaybillCostId(item.getWaybillCostId());
                update.setCostAmount(item.getCostAmount());
                update.setRemark(item.getRemark());
                updates.add(update);
            }
        }
        return updates;
    }

    private static List<WaybillReceiveCostDO> prepareReceiveUpdates(List<WaybillReceiveCostItemDTO> items,
                                                                    Map<Long, WaybillReceiveCostDO> stored) {
        Set<Long> seen = new HashSet<>();
        List<WaybillReceiveCostDO> updates = new ArrayList<>();
        for (WaybillReceiveCostItemDTO item : items) {
            if (item == null || item.getWaybillReceiveCostId() == null || item.getWaybillReceiveCostId() <= 0) throw business("应收费用明细参数不完整");
            requireInputAmount(item.getCostAmount(), item.getRemark());
            if (!seen.add(item.getWaybillReceiveCostId())) throw business("应收费用明细ID重复");
            WaybillReceiveCostDO current = stored.get(item.getWaybillReceiveCostId());
            if (current == null) throw business("应收费用明细不存在或不属于该运单");
            if (item.getCostAmount().compareTo(current.getCostAmount()) != 0
                    || !Objects.equals(item.getRemark(), current.getRemark())) {
                WaybillReceiveCostDO update = new WaybillReceiveCostDO();
                update.setWaybillReceiveCostId(item.getWaybillReceiveCostId());
                update.setCostAmount(item.getCostAmount());
                update.setRemark(item.getRemark());
                updates.add(update);
            }
        }
        return updates;
    }

    private static void applyUpdates(Map<Long, WaybillCostDO> byId, List<WaybillCostDO> updates) {
        for (WaybillCostDO update : updates) {
            WaybillCostDO current = byId.get(update.getWaybillCostId());
            current.setCostAmount(update.getCostAmount());
            current.setRemark(update.getRemark());
        }
    }

    private static void applyReceiveUpdates(Map<Long, WaybillReceiveCostDO> byId,
                                            List<WaybillReceiveCostDO> updates) {
        for (WaybillReceiveCostDO update : updates) {
            WaybillReceiveCostDO current = byId.get(update.getWaybillReceiveCostId());
            current.setCostAmount(update.getCostAmount());
            current.setRemark(update.getRemark());
        }
    }

    private static void validateAmountsNotLocked(List<WaybillCostDO> updates, Map<Long, WaybillCostDO> stored,
                                                  List<PayOrderDO> active, WaybillDO waybill) {
        boolean cashLocked = isLockedStatus(waybill.getCashPayStatus(), active, CASH_TYPE);
        boolean oilLocked = isLockedStatus(waybill.getOilCardPayStatus(), active, OIL_CARD_TYPE);
        for (WaybillCostDO update : updates) {
            WaybillCostDO current = stored.get(update.getWaybillCostId());
            int category = requireCategory(current.getCostItemCategory());
            if (update.getCostAmount().compareTo(current.getCostAmount()) != 0
                    && (category == OIL_CARD_CATEGORY ? oilLocked : cashLocked)) {
                throw business(category == OIL_CARD_CATEGORY ? "油卡费用已进入申请或支付流程，不能修改金额" : "现金费用已进入申请或支付流程，不能修改金额");
            }
            if (update.getCostAmount().compareTo(current.getPaidCostAmount()) < 0) {
                throw business("费用金额不能小于已支付金额");
            }
        }
    }

    private static boolean isLockedStatus(Integer status, List<PayOrderDO> active, int type) {
        if (status == null || !Set.of(0, 10, 20, 25, 50).contains(status)) throw business("运单结算状态缺失或无效");
        boolean hasActiveOrder = active.stream().anyMatch(order -> Objects.equals(order.getPayOrderType(), type));
        if (hasActiveOrder != (status == 10 || status == 20 || status == 25)) {
            throw business("付款单与运单结算状态不一致，请先核查数据");
        }
        return hasActiveOrder;
    }

    private static void summarize(List<WaybillCostDO> payable, List<WaybillReceiveCostDO> receive,
                                  WaybillDO totals) {
        BigDecimal payableTotal = BigDecimal.ZERO, cash = BigDecimal.ZERO, oil = BigDecimal.ZERO;
        for (WaybillCostDO item : payable) {
            BigDecimal amount = item.getCostAmount();
            payableTotal = payableTotal.add(amount);
            if (item.getCostItemCategory() == OIL_CARD_CATEGORY) oil = oil.add(amount);
            else cash = cash.add(amount);
        }
        BigDecimal receiveTotal = sum(receive.stream().map(WaybillReceiveCostDO::getCostAmount).toList(), "应收费用汇总");
        validatePrecision(payableTotal, "应付汇总");
        validatePrecision(cash, "现金汇总");
        validatePrecision(oil, "油卡汇总");
        validatePrecision(receiveTotal, "应收汇总");
        if (payableTotal.compareTo(cash.add(oil)) != 0) throw business("应付汇总与现金、油卡分类金额不一致");
        totals.setReceiveAmount(receiveTotal);
        totals.setPayableAmount(payableTotal);
        totals.setPayableCashAmount(cash);
        totals.setPayableOilCardAmount(oil);
    }

    private static PayStatus derivePayStatus(List<PayOrderDO> active) {
        Set<Integer> seen = new HashSet<>();
        for (PayOrderDO order : active) {
            if (order.getPayOrderType() == null || !Set.of(CASH_TYPE, OIL_CARD_TYPE).contains(order.getPayOrderType())
                    || !seen.add(order.getPayOrderType())) throw business("存在重复或类型无效的有效付款单");
        }
        int cash = categoryStatus(active, CASH_TYPE);
        int oil = categoryStatus(active, OIL_CARD_TYPE);
        return new PayStatus(cash, oil);
    }

    private static int categoryStatus(List<PayOrderDO> active, int type) {
        List<Integer> statuses = active.stream().filter(order -> Objects.equals(order.getPayOrderType(), type))
                .map(PayOrderDO::getPayOrderStatus).toList();
        if (statuses.isEmpty()) return 0;
        if (statuses.stream().anyMatch(status -> Objects.equals(status, 10))) return 10;
        if (statuses.stream().allMatch(status -> Objects.equals(status, 20))) return 20;
        if (statuses.stream().anyMatch(status -> Objects.equals(status, 25))) return 25;
        throw business("付款单状态数据无效，不能更新运单支付状态");
    }

    private static int deriveOverall(int cash, int oil) {
        if (cash == 10 || oil == 10) return 10;
        if (cash == 0 && oil == 0) return 0;
        if (cash == 25 || oil == 25) return 25;
        if ((cash == 0 || cash == 20) && (oil == 0 || oil == 20)) return 20;
        throw business("运单现金/油卡支付状态组合无效");
    }

    private static int requireCategory(Integer category) {
        if (category == null || !KNOWN_COST_CATEGORIES.contains(category)) throw business("费用分类缺失或无效，请先修复费用数据");
        return category;
    }

    private static BigDecimal sum(List<BigDecimal> values, String field) {
        BigDecimal result = values.stream().filter(Objects::nonNull).reduce(BigDecimal.ZERO, BigDecimal::add);
        validatePrecision(result, field);
        return result;
    }

    private static void validatePrecision(BigDecimal value, String field) {
        if (value == null || value.scale() > 4 || value.abs().compareTo(DECIMAL_MAX) > 0) throw business(field + "超出数据库金额精度");
    }

    private static void requireInputAmount(BigDecimal amount, String remark) {
        validatePrecision(amount, "费用金额");
        if (amount.signum() < 0) throw business("费用金额不能小于0");
        if (remark != null && remark.length() > 1000) throw business("费用备注长度不能超过1000");
    }

    private static void requireNotCancelled(WaybillDO waybill) {
        if (waybill.getWaybillStatus() != null && waybill.getWaybillStatus() == WAYBILL_CANCELLED) 
            throw business("运单已作废，不能操作费用");
    }
    
    /** 校验快照字段长度 */
    private static void validateSnapshotFieldLengths(List<WaybillCostDO> costs) {
        for (WaybillCostDO cost : costs) {
            if (cost.getCostItemName() == null || cost.getCostItemName().length() > 100)
                throw business("费用名称长度不能超过100");
            if (cost.getRemark() != null && cost.getRemark().length() > 255)
                throw business("费用备注长度不能超过255");
        }
    }

    private static boolean hasText(String value) { return value != null && !value.isBlank(); }

    private static BusinessException business(String message) {
        return new BusinessException(ResultStatus.FAIL, message);
    }

    private record PayStatus(int cash, int oilCard) { }

    /* ===== 费用详情/统计（运单管理3-4，爱睡觉）===== */

    @Override
    public WaybillFeeStatisticsVO countWaybillFeeStatistics(WaybillPageQuery query) {
        Long enterpriseId = access.requireEnterpriseId();
        WaybillFeeMapper.FeeStatisticsResult result = feeMapper.countWaybillFeeStatistics(query, enterpriseId);
        // SQL 已返回一行合计，此处只转换数据访问结果。
        WaybillFeeStatisticsVO statistics = new WaybillFeeStatisticsVO();
        BeanUtils.copyProperties(result, statistics);
        return statistics;
    }

    /** {@inheritDoc} */
    @Override
    public WaybillFeeDetailVO getWaybillFeeDetail(Long waybillId) {
        Long enterpriseId = access.requireEnterpriseId();
        WaybillDO waybill = waybillMapper.selectWaybillById(waybillId, enterpriseId);
        if (waybill == null) {
            throw new BusinessException(ResultStatus.FAIL, "运单不存在或无权访问");
        }

        WaybillFeeDetailVO detail = new WaybillFeeDetailVO();
        BeanUtils.copyProperties(waybill, detail, "orderType");
        fillRelatedFields(detail, waybill);
        detail.setCostList(listPayableCosts(waybillId, enterpriseId));
        detail.setReceiveCostList(listReceiveCosts(waybillId, enterpriseId));
        return detail;
    }

    /**
     * 补充费用页关联资料，其中订单类型取订单记录，货主使用全称。
     */
    private void fillRelatedFields(WaybillFeeDetailVO detail, WaybillDO waybill) {
        if (waybill.getOrderId() != null) {
            OrderDO order = waybillMapper.selectOrderById(waybill.getOrderId());
            if (order != null) {
                detail.setOrderNo(order.getOrderNo());
                detail.setOrderType(order.getOrderType());
            }
        }
        if (waybill.getShipperId() != null) {
            ShipperDO shipper = waybillMapper.selectShipperById(waybill.getShipperId());
            if (shipper != null) {
                detail.setShipperName(shipper.getConsignor());
            }
        }
        if (waybill.getDriverId() != null) {
            DriverDO driver = waybillMapper.selectDriverById(waybill.getDriverId());
            if (driver != null) {
                detail.setDriverName(driver.getDriverName());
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
}
