package com.zeroone.star.j8.receivable.service.impl;

import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.zeroone.star.j8.receivable.constant.SubmitSettlementConstants;
import com.zeroone.star.j8.receivable.entity.TReceiveOrder;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderInvoice;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderMailAddress;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderWaybill;
import com.zeroone.star.j8.receivable.entity.TWaybill;
import com.zeroone.star.j8.receivable.entity.TWaybillReceiveCost;
import com.zeroone.star.j8.receivable.excel.SubmitSettlementExcelRow;
import com.zeroone.star.j8.receivable.exception.BusinessException;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderInvoiceMapper;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderMailAddressMapper;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderMapper;
import com.zeroone.star.j8.receivable.mapper.TReceiveOrderWaybillMapper;
import com.zeroone.star.j8.receivable.mapper.TWaybillMapper;
import com.zeroone.star.j8.receivable.mapper.TWaybillReceiveCostMapper;
import com.zeroone.star.j8.receivable.service.ITReceiveOrderNumberService;
import com.zeroone.star.j8.receivable.service.ITSubmitSettlementService;
import com.zeroone.star.project.dto.FileDTO;
import com.zeroone.star.project.dto.j8.receivable.SubmitAndInvoiceDTO;
import com.zeroone.star.project.dto.j8.receivable.SubmitSettlementDTO;
import com.zeroone.star.project.query.j8.receivable.SubmitSettlementQuery;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.time.YearMonth;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.Set;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：提交核算 服务实现
 * </p>
 * <p>两个入口共用一条主流程：加载运单（锁行）→ 幂等过滤 → 前置校验 →
 * 按（企业、货主、账期）归集收款单（新建或乐观锁并入）→ 批量写运单明细 →
 * 批量回写 submit_receive_flag 并改写 business_date。</p>
 * <p>区别只有两处：</p>
 * <ul>
 *   <li>提交核算：收款单 make_invoice_flag = 0，不写开票信息与邮寄信息；</li>
 *   <li>提交核算并开票：收款单 make_invoice_flag 置 1，并登记一条「待开票」的开票信息与邮寄信息。
 *       只是登记开票申请，发票号 / 开票时间 / 已开票状态由后续「申请开票」环节写入。</li>
 * </ul>
 * <p>整批在一个事务里，任一环节抛 BusinessException 全部回滚，运单标记保持 0。</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
@Slf4j
@Service
@RequiredArgsConstructor
public class TSubmitSettlementServiceImpl implements ITSubmitSettlementService {

    private final TWaybillMapper waybillMapper;

    private final TWaybillReceiveCostMapper waybillReceiveCostMapper;

    private final TReceiveOrderMapper receiveOrderMapper;

    private final TReceiveOrderWaybillMapper receiveOrderWaybillMapper;

    private final TReceiveOrderInvoiceMapper receiveOrderInvoiceMapper;

    private final TReceiveOrderMailAddressMapper receiveOrderMailAddressMapper;

    private final ITReceiveOrderNumberService receiveOrderNumberService;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void submit(SubmitSettlementDTO dto) {
        doSubmit(new SubmitCommand(dto.getWaybillIds(), dto.getBusinessDate(), dto.getRemark(),
                FileDTO.firstUrl(dto.getAttachment()), false, null));
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public void submitAndInvoice(SubmitAndInvoiceDTO dto) {
        List<OrderSubmitResult> results = doSubmit(new SubmitCommand(dto.getWaybillIds(),
                dto.getBusinessDate(), null, null, true, dto.getTaxPoint()));
        saveInvoiceAndMailAddress(results, dto);
    }

    @Override
    public List<SubmitSettlementExcelRow> listExportRows(SubmitSettlementQuery query) {
        SubmitSettlementQuery condition = query == null ? new SubmitSettlementQuery() : query;
        condition.setWaybillNumber(trimToNull(condition.getWaybillNumber()));
        condition.setShipperName(trimToNull(condition.getShipperName()));
        condition.setBusinessDateStart(trimToNull(condition.getBusinessDateStart()));
        condition.setBusinessDateEnd(trimToNull(condition.getBusinessDateEnd()));
        return waybillMapper.selectExportList(condition);
    }

    /**
     * 提交核算主流程，返回本次实际处理到的收款单，供「提交并开票」继续写子表
     *
     * @param command 本次提交的入参快照
     * @return 每张收款单及其本批金额
     */
    private List<OrderSubmitResult> doSubmit(SubmitCommand command) {
        List<Long> waybillIds = distinctIds(command.waybillIds());
        List<TWaybill> waybills = waybillMapper.selectSubmitList(waybillIds);
        checkWaybillExists(waybillIds, waybills);

        List<TWaybill> toSubmit = waybills.stream()
                .filter(waybill -> waybill.getSubmitReceiveFlag() == null
                        || waybill.getSubmitReceiveFlag().intValue() != SubmitSettlementConstants.SUBMIT_RECEIVE_FLAG_YES)
                .toList();
        if (toSubmit.isEmpty()) {
            throw new BusinessException(SubmitSettlementConstants.MSG_ALL_SUBMITTED);
        }
        checkSameShipperAndEnterprise(toSubmit);
        checkWaybillPrecondition(toSubmit, command.businessDate());

        Map<Long, BigDecimal> receiveAmounts = loadReceiveAmounts(toSubmit);
        Map<GroupKey, List<TWaybill>> groups = groupBySettlementKey(toSubmit, command.businessDate());

        int makeInvoiceFlag = command.needInvoice()
                ? SubmitSettlementConstants.MAKE_INVOICE_FLAG_YES
                : SubmitSettlementConstants.MAKE_INVOICE_FLAG_NO;
        List<OrderSubmitResult> results = new ArrayList<>(groups.size());
        groups.forEach((key, groupWaybills) -> results.add(
                saveReceiveOrder(key, groupWaybills, receiveAmounts, command, makeInvoiceFlag)));

        List<Long> submittedIds = toSubmit.stream().map(TWaybill::getWaybillId).toList();
        int updated = waybillMapper.updateSubmitReceiveFlag(submittedIds,
                SubmitSettlementConstants.SUBMIT_RECEIVE_FLAG_YES, command.businessDate());
        if (updated != submittedIds.size()) {
            throw new BusinessException("运单提交状态已被其他批次修改，请重试");
        }
        log.info("提交核算完成，运单 {} 张，收款单 {} 张，是否需要开票={}",
                submittedIds.size(), results.size(), makeInvoiceFlag);
        return results;
    }

    /**
     * 去重并保留请求顺序，顺带挡掉空ID
     */
    private List<Long> distinctIds(List<Long> rawWaybillIds) {
        Set<Long> ids = rawWaybillIds.stream().filter(Objects::nonNull)
                .collect(Collectors.toCollection(LinkedHashSet::new));
        if (ids.isEmpty()) {
            throw new BusinessException("运单ID不能为空");
        }
        return new ArrayList<>(ids);
    }

    /**
     * 前置条件一：运单必须都存在
     */
    private void checkWaybillExists(List<Long> waybillIds, List<TWaybill> waybills) {
        if (waybills.size() == waybillIds.size()) {
            return;
        }
        Set<Long> existIds = waybills.stream().map(TWaybill::getWaybillId).collect(Collectors.toSet());
        String missing = waybillIds.stream().filter(id -> !existIds.contains(id))
                .map(String::valueOf).collect(Collectors.joining("、"));
        throw new BusinessException("运单不存在：" + missing);
    }

    /**
     * 前置条件二：整批必须属于同一货主、同一企业。
     * 一张收款单只有一个货主，并且「提交核算并开票」只会登记一份受票方信息，
     * 跨货主 / 跨企业会让收款单与受票方对不上，所以整批直接报错
     */
    private void checkSameShipperAndEnterprise(List<TWaybill> waybills) {
        TWaybill first = waybills.get(0);
        for (TWaybill waybill : waybills) {
            if (!Objects.equals(first.getShipperId(), waybill.getShipperId())) {
                throw new BusinessException(SubmitSettlementConstants.MSG_DIFFERENT_SHIPPER);
            }
            if (!Objects.equals(first.getEnterpriseId(), waybill.getEnterpriseId())) {
                throw new BusinessException(SubmitSettlementConstants.MSG_DIFFERENT_ENTERPRISE);
            }
        }
    }

    /**
     * 前置条件三、四：运输完成、审核通过，且能归集出账期
     *
     * @param businessDate 本次选择的业务日期，为空时退回运单自身的业务日期
     */
    private void checkWaybillPrecondition(List<TWaybill> waybills, LocalDateTime businessDate) {
        for (TWaybill waybill : waybills) {
            String number = waybill.getWaybillNumber();
            if (Integer.valueOf(SubmitSettlementConstants.WAYBILL_STATUS_VOID).equals(waybill.getWaybillStatus())) {
                throw new BusinessException("运单[" + number + "]已作废，不能提交核算");
            }
            if (!Integer.valueOf(SubmitSettlementConstants.WAYBILL_STATUS_COMPLETED).equals(waybill.getWaybillStatus())) {
                throw new BusinessException("运单[" + number + "]状态不是运输完成，不能提交核算");
            }
            if (!Integer.valueOf(SubmitSettlementConstants.WAYBILL_AUDIT_APPROVED).equals(waybill.getAuditStatus())) {
                throw new BusinessException("运单[" + number + "]未审核通过，不能提交核算");
            }
            if (businessDate == null && waybill.getBusinessDate() == null) {
                throw new BusinessException("运单[" + number + "]业务日期为空，无法归集账期");
            }
        }
    }

    /**
     * 前置条件五：应收金额必须大于 0。
     * 金额口径以 t_waybill.receive_amount 为准（与运单列表、提交弹窗展示的应收合计一致），
     * 为 0 或空时回退到 t_waybill_receive_cost 的明细合计，兼容历史未回写运单金额的数据
     */
    private Map<Long, BigDecimal> loadReceiveAmounts(List<TWaybill> waybills) {
        Map<Long, BigDecimal> amountMap = new HashMap<>(waybills.size());
        List<Long> fallbackIds = new ArrayList<>();
        for (TWaybill waybill : waybills) {
            BigDecimal amount = waybill.getReceiveAmount();
            if (amount != null && amount.compareTo(SubmitSettlementConstants.MIN_RECEIVE_AMOUNT) > 0) {
                amountMap.put(waybill.getWaybillId(), amount);
            } else {
                fallbackIds.add(waybill.getWaybillId());
            }
        }
        if (!fallbackIds.isEmpty()) {
            waybillReceiveCostMapper.selectCostSumByWaybillIds(fallbackIds).stream()
                    .filter(cost -> cost.getWaybillId() != null && cost.getCostAmount() != null)
                    .collect(Collectors.toMap(TWaybillReceiveCost::getWaybillId, TWaybillReceiveCost::getCostAmount,
                            BigDecimal::add))
                    .forEach((waybillId, amount) -> {
                        if (amount.compareTo(SubmitSettlementConstants.MIN_RECEIVE_AMOUNT) > 0) {
                            amountMap.put(waybillId, amount);
                        }
                    });
        }
        for (TWaybill waybill : waybills) {
            if (amountMap.get(waybill.getWaybillId()) == null) {
                throw new BusinessException("运单[" + waybill.getWaybillNumber() + "]应收金额为 0，不能提交核算");
            }
        }
        return amountMap;
    }

    /**
     * 归集分组键：企业 + 货主 + 账期（业务日期所在月份）。
     * 业务日期优先用本次弹窗选择值，未传时用运单自身的业务日期
     */
    private Map<GroupKey, List<TWaybill>> groupBySettlementKey(List<TWaybill> waybills,
                                                               LocalDateTime businessDate) {
        Map<GroupKey, List<TWaybill>> groups = new LinkedHashMap<>();
        for (TWaybill waybill : waybills) {
            LocalDateTime effectiveDate = businessDate != null ? businessDate : waybill.getBusinessDate();
            GroupKey key = new GroupKey(waybill.getEnterpriseId(), waybill.getShipperId(),
                    YearMonth.from(effectiveDate));
            groups.computeIfAbsent(key, k -> new ArrayList<>()).add(waybill);
        }
        return groups;
    }

    /**
     * 一个分组落一张收款单：没有待对账的单就新建，有就乐观锁并入
     */
    private OrderSubmitResult saveReceiveOrder(GroupKey key, List<TWaybill> waybills,
                                               Map<Long, BigDecimal> receiveAmounts,
                                               SubmitCommand command, int makeInvoiceFlag) {
        BigDecimal groupAmount = waybills.stream()
                .map(waybill -> receiveAmounts.get(waybill.getWaybillId()))
                .reduce(BigDecimal.ZERO, BigDecimal::add);
        LocalDateTime monthStart = key.period().atDay(1).atStartOfDay();
        Long receiveOrderId = obtainReceiveOrderId(key, monthStart, groupAmount, command, makeInvoiceFlag);
        saveReceiveOrderWaybills(receiveOrderId, waybills, receiveAmounts);
        return new OrderSubmitResult(receiveOrderId, groupAmount);
    }

    /**
     * 取可写入的收款单ID：新建或并入已有单
     */
    private Long obtainReceiveOrderId(GroupKey key, LocalDateTime monthStart, BigDecimal groupAmount,
                                      SubmitCommand command, int makeInvoiceFlag) {
        LocalDateTime monthEnd = monthStart.plusMonths(1);
        TReceiveOrder pending = receiveOrderMapper.selectPendingByGroup(
                key.enterpriseId(), key.shipperId(), monthStart, monthEnd);
        if (pending == null) {
            return createReceiveOrder(key, monthStart, groupAmount, command, makeInvoiceFlag);
        }
        return mergeReceiveOrder(pending, groupAmount, monthStart, monthEnd, command, makeInvoiceFlag)
                .getReceiveOrderId();
    }

    /**
     * 新建收款单：check_status / invoice_status / verification_flag 等状态列走表默认值，
     * 只需要显式写入开票意向、税点、备注、附件与账期
     */
    private Long createReceiveOrder(GroupKey key, LocalDateTime monthStart, BigDecimal amount,
                                    SubmitCommand command, int makeInvoiceFlag) {
        TReceiveOrder receiveOrder = new TReceiveOrder();
        receiveOrder.setReceiveOrderNumber(receiveOrderNumberService.nextReceiveOrderNumber());
        receiveOrder.setShipperId(key.shipperId());
        receiveOrder.setEnterpriseId(key.enterpriseId());
        receiveOrder.setMakeInvoiceFlag(makeInvoiceFlag == SubmitSettlementConstants.MAKE_INVOICE_FLAG_YES);
        receiveOrder.setTotalAmount(amount);
        receiveOrder.setTaxPoint(command.taxPoint());
        receiveOrder.setRemark(command.remark());
        receiveOrder.setAttachment(command.attachment());
        receiveOrder.setBusinessDate(monthStart);
        receiveOrder.setAccountPeriodDate(monthStart.plusMonths(1).minusDays(1));
        receiveOrderMapper.insert(receiveOrder);
        return receiveOrder.getReceiveOrderId();
    }

    /**
     * 并入已有收款单：update_version 乐观锁，冲突后重新读一次再试一遍。
     * make_invoice_flag 只升不降，避免后到的「提交核算」把需要开票的收款单抹成不需要开票
     */
    private TReceiveOrder mergeReceiveOrder(TReceiveOrder pending, BigDecimal amount,
                                            LocalDateTime monthStart, LocalDateTime monthEnd,
                                            SubmitCommand command, int makeInvoiceFlag) {
        TReceiveOrder current = pending;
        for (int retry = 0; retry <= SubmitSettlementConstants.MERGE_RETRY_TIMES; retry++) {
            int rows = receiveOrderMapper.addTotalAmount(current.getReceiveOrderId(), amount,
                    current.getUpdateVersion(), makeInvoiceFlag, command.taxPoint(),
                    command.remark(), command.attachment());
            if (rows > 0) {
                return current;
            }
            log.warn("收款单 {} 乐观锁冲突，第 {} 次重试", current.getReceiveOrderId(), retry + 1);
            TReceiveOrder reload = receiveOrderMapper.selectPendingByGroup(
                    current.getEnterpriseId(), current.getShipperId(), monthStart, monthEnd);
            if (reload == null) {
                throw new BusinessException("收款单已被对账或作废，不能并入，请重新提交");
            }
            current = reload;
        }
        throw new BusinessException("收款单正在被其他操作修改，请稍后重试");
    }

    /**
     * 批量写运单明细，一张运单一行
     */
    private void saveReceiveOrderWaybills(Long receiveOrderId, List<TWaybill> waybills,
                                          Map<Long, BigDecimal> receiveAmounts) {
        List<TReceiveOrderWaybill> details = new ArrayList<>(waybills.size());
        for (TWaybill waybill : waybills) {
            TReceiveOrderWaybill detail = new TReceiveOrderWaybill();
            detail.setReceiveWaybillId(IdWorker.getId());
            detail.setReceiveOrderId(receiveOrderId);
            detail.setWaybillId(waybill.getWaybillId());
            detail.setReceiveAmount(receiveAmounts.get(waybill.getWaybillId()));
            details.add(detail);
        }
        receiveOrderWaybillMapper.insertBatch(details);
    }

    /**
     * 提交并开票：每张收款单登记一条开票信息与一条邮寄信息。
     * 只写「待开票」状态，不写发票号 / 开票时间 / 已开票状态，实际开票由申请开票接口完成
     */
    private void saveInvoiceAndMailAddress(List<OrderSubmitResult> results, SubmitAndInvoiceDTO dto) {
        for (OrderSubmitResult result : results) {
            receiveOrderInvoiceMapper.insert(buildInvoice(result, dto));
            receiveOrderMailAddressMapper.insert(buildMailAddress(result.receiveOrderId(), dto));
        }
    }

    /**
     * 组装开票信息：字段逐个显式映射，避免 BeanUtils 因字段名不一致静默丢值
     */
    private TReceiveOrderInvoice buildInvoice(OrderSubmitResult result, SubmitAndInvoiceDTO dto) {
        TReceiveOrderInvoice invoice = new TReceiveOrderInvoice();
        invoice.setReceiveOrderId(result.receiveOrderId());
        invoice.setInvoiceType(dto.getInvoiceType());
        invoice.setInvoiceKindType(dto.getInvoiceKindType());
        invoice.setInvoiceAmount(resolveInvoiceAmount(dto.getInvoiceAmount(), result.receiveAmount()));
        invoice.setInvoiceName(dto.getInvoiceName());
        invoice.setInvoiceNo(dto.getInvoiceNo());
        invoice.setInvoicePhone(dto.getInvoicePhone());
        invoice.setInvoiceBankName(dto.getInvoiceBankName());
        invoice.setInvoiceBankNo(dto.getInvoiceBankNo());
        invoice.setInvoiceAddress(dto.getInvoiceAddress());
        invoice.setInvoiceRemark(dto.getInvoiceRemark());
        invoice.setInvoiceAttachment(dto.getInvoiceAttachment());
        invoice.setInvoiceStatus(SubmitSettlementConstants.INVOICE_STATUS_PENDING);
        return invoice;
    }

    /**
     * 组装邮寄信息
     */
    private TReceiveOrderMailAddress buildMailAddress(Long receiveOrderId, SubmitAndInvoiceDTO dto) {
        TReceiveOrderMailAddress mailAddress = new TReceiveOrderMailAddress();
        mailAddress.setReceiveOrderId(receiveOrderId);
        mailAddress.setReceivePerson(dto.getReceivePerson());
        mailAddress.setReceivePersonPhone(dto.getReceivePersonPhone());
        mailAddress.setReceiveProvinceCode(dto.getReceiveProvinceCode());
        mailAddress.setReceiveProvinceName(dto.getReceiveProvinceName());
        mailAddress.setReceiveCityCode(dto.getReceiveCityCode());
        mailAddress.setReceiveCityName(dto.getReceiveCityName());
        mailAddress.setReceiveDistrictCode(dto.getReceiveDistrictCode());
        mailAddress.setReceiveDistrictName(dto.getReceiveDistrictName());
        mailAddress.setReceiveAddress(dto.getReceiveAddress());
        mailAddress.setEmail(dto.getEmail());
        return mailAddress;
    }

    /**
     * 开票金额：前端不传时按本批应收合计回填；传了则只允许小于等于本批应收合计（支持部分开票），
     * 避免开票金额与收款单金额对不上
     */
    private BigDecimal resolveInvoiceAmount(BigDecimal requested, BigDecimal batchAmount) {
        if (requested == null) {
            return batchAmount;
        }
        if (requested.compareTo(batchAmount) > 0) {
            throw new BusinessException("开票金额不能超过本批应收合计 " + batchAmount.toPlainString());
        }
        return requested;
    }

    /**
     * 空串转 null，避免动态 SQL 拼出 LIKE '%%' 或非法日期
     */
    private String trimToNull(String value) {
        if (value == null || value.isBlank()) {
            return null;
        }
        return value.trim();
    }

    /**
     * 归集分组键
     *
     * @param enterpriseId 企业ID
     * @param shipperId    货主ID
     * @param period       账期（业务日期所在月份）
     */
    private record GroupKey(Long enterpriseId, Long shipperId, YearMonth period) {
    }

    /**
     * 本次处理到的收款单结果
     *
     * @param receiveOrderId 收款单ID
     * @param receiveAmount  本批运单应收合计
     */
    private record OrderSubmitResult(Long receiveOrderId, BigDecimal receiveAmount) {
    }

    /**
     * 提交入参快照，两个入口只在「是否需要开票」和开票字段上有差别
     *
     * @param waybillIds   运单ID集合
     * @param businessDate 业务日期，可为 null
     * @param remark       收款单备注，可为 null
     * @param attachment   收款单附件，可为 null
     * @param needInvoice  是否需要开票，决定收款单 make_invoice_flag
     * @param taxPoint     税点，可为 null
     */
    private record SubmitCommand(List<Long> waybillIds, LocalDateTime businessDate, String remark,
                                 String attachment, boolean needInvoice, BigDecimal taxPoint) {
    }
}
