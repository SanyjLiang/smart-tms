package com.zeroone.star.tmsap.service;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.j5.ap.TwT.PayOrderCreateDTO;
import com.zeroone.star.project.dto.j5.ap.ayou.CancelPayDTO;
import com.zeroone.star.project.dto.j5.ap.ayou.OilCardRechargeDTO;
import com.zeroone.star.project.vo.j5.ap.TwT.PayOrderDetailVO;
import com.zeroone.star.tmsap.entity.TOilCard;
import com.zeroone.star.tmsap.entity.TOilCardBalanceRecord;
import com.zeroone.star.tmsap.entity.TPayOrder;
import com.zeroone.star.tmsap.entity.TWaybill;
import com.zeroone.star.tmsap.enums.PayOrderAuditResult;
import com.zeroone.star.tmsap.enums.PayOrderAuditStatus;
import com.zeroone.star.tmsap.enums.PayOrderStatusEnum;
import com.zeroone.star.tmsap.enums.PayOrderTypeEnum;
import com.zeroone.star.tmsap.mapper.TPayOrderMapper;
import com.zeroone.star.tmsap.mapper.TWaybillMapper;
import com.zeroone.star.tmsap.mapper.ayoumapper.TOilCardBalanceRecordMapper;
import com.zeroone.star.tmsap.mapper.ayoumapper.TOilCardMapper;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.time.ZoneId;
import java.util.List;

@Slf4j
@Service
public class PayOrderServiceImpl extends ServiceImpl<TPayOrderMapper, TPayOrder> implements IPayOrderService_ayou {

    @Resource
    private TWaybillMapper waybillMapper;
    @Resource
    private TOilCardMapper oilCardMapper;
    @Resource
    private TOilCardBalanceRecordMapper oilCardBalanceRecordMapper;

    // TODO 1: private void updateWaybillPayStatus(Long waybillId)

    /**
     * 根据运单ID重新汇总并更新运单的付款状态
     *
     * @param waybillId 运单ID
     */
    private void updateWaybillPayStatus(Long waybillId) {
        if (waybillId == null || waybillId <= 0) {
            return;
        }

        // 1. 先查出运单本身，确保运单存在
        TWaybill dbWaybill = waybillMapper.selectById(waybillId);
        if (dbWaybill == null) {
            log.warn("关联运单 [{}] 不存在，跳过状态同步", waybillId);
            return;
        }

        // 2. 查询该运单下所有“未作废”的有效付款单（pay_order_status != 50）
        LambdaQueryWrapper<TPayOrder> queryWrapper = new LambdaQueryWrapper<>();
        queryWrapper.eq(TPayOrder::getWaybillId, waybillId)
                .ne(TPayOrder::getPayOrderStatus, PayOrderStatusEnum.CANCEL.getValue());
        List<TPayOrder> activeOrders = this.list(queryWrapper);

        // 3. 如果有效付款单列表为空（说明全都作废了），运单三个付款状态全部重置为 0（未申请）
        if (activeOrders == null || activeOrders.isEmpty()) {
            TWaybill resetWaybill = new TWaybill();
            resetWaybill.setWaybillId(waybillId);
            resetWaybill.setPayStatus((byte) 0);
            resetWaybill.setCashPayStatus((byte) 0);
            resetWaybill.setOilCardPayStatus((byte) 0);
            waybillMapper.updateById(resetWaybill);
            return;
        }

        // 4. 从有效单据中，分别找出“油卡付款单”和“现金付款单”
        TPayOrder oilCardOrder = activeOrders.stream()
                .filter(o -> PayOrderTypeEnum.OIL_CARD.equalsValue(o.getPayOrderType()))
                .findFirst()
                .orElse(null);

        TPayOrder cashOrder = activeOrders.stream()
                .filter(o -> PayOrderTypeEnum.CASH.equalsValue(o.getPayOrderType()))
                .findFirst()
                .orElse(null);

        // 5. 提取各自的状态（如果还没申请对应类型的付款单，状态就取 0 未申请）
        int oilCardPayStatus = (oilCardOrder != null && oilCardOrder.getPayOrderStatus() != null)
                ? oilCardOrder.getPayOrderStatus()
                : PayOrderStatusEnum.NO_APPLY.getValue();

        int cashPayStatus = (cashOrder != null && cashOrder.getPayOrderStatus() != null)
                ? cashOrder.getPayOrderStatus()
                : PayOrderStatusEnum.NO_APPLY.getValue();

        // 6. 判断这笔运单实际上需要付哪些费用（注意 BigDecimal 要用 compareTo 比较大小）
        boolean needPayOilCard = dbWaybill.getPayableOilCardAmount() != null
                && dbWaybill.getPayableOilCardAmount().compareTo(BigDecimal.ZERO) > 0;
        boolean needPayCash = dbWaybill.getPayableCashAmount() != null
                && dbWaybill.getPayableCashAmount().compareTo(BigDecimal.ZERO) > 0;

        // 7. 汇总计算运单的总付款状态 payStatus
        int payStatus = PayOrderStatusEnum.NO_APPLY.getValue();
        if (!needPayOilCard && needPayCash) {
            // 只需要付现金
            payStatus = cashPayStatus;
        } else if (needPayOilCard && !needPayCash) {
            // 只需要付油卡
            payStatus = oilCardPayStatus;
        } else if (needPayOilCard && needPayCash) {
            // 现金和油卡都要付：取较小的状态（木桶效应：比如 10未支付 < 20已支付，只要有一边没付完，总状态就是未支付）
            payStatus = Math.min(oilCardPayStatus, cashPayStatus);
        }

        // 8. 更新回 t_waybill 表（注意 TWaybill 实体里状态字段类型是 Byte，需要强转）
        TWaybill updateWaybill = new TWaybill();
        updateWaybill.setWaybillId(waybillId);
        updateWaybill.setOilCardPayStatus((byte) oilCardPayStatus);
        updateWaybill.setCashPayStatus((byte) cashPayStatus);
        updateWaybill.setPayStatus((byte) payStatus);
        waybillMapper.updateById(updateWaybill);
    }

    // TODO 2: cancelPayOrder(CancelPayDTO dto)
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long cancelPayOrder(CancelPayDTO dto) {
        TPayOrder payOrder = this.getById(dto.getPayOrderId());
        if(payOrder == null) {
            throw new IllegalArgumentException("付款单不存在");
        }
        // 1. 审核状态校验（仅审核通过的单据允许作废）
        if (!Integer.valueOf(PayOrderAuditStatus.APPROVED).equals(payOrder.getAuditStatus())) {
            throw new IllegalStateException("该单据尚未审核通过，无法作废");
        }
        // 2. 核销状态校验（1表示已核销，仅未核销单据允许作废）
        if (Integer.valueOf(1).equals(payOrder.getVerificationFlag())) {
            throw new IllegalStateException("只能对未核销的单据进行作废");
        }
        // 3. 付款状态校验
        Integer status = payOrder.getPayOrderStatus();
        if (!PayOrderStatusEnum.NO_PAY.equalsValue(status)
                && !PayOrderStatusEnum.PAID.equalsValue(status)) {
            throw new IllegalStateException("当前状态不可作废，仅未支付或已支付的单据支持作废");
        }
        // 4. 作废操作：更新付款单状态为作废
        TPayOrder payOrderToUpdate = new TPayOrder();
        payOrderToUpdate.setPayOrderId(payOrder.getPayOrderId());
        payOrderToUpdate.setPayOrderStatus(PayOrderStatusEnum.CANCEL.getValue());
//        if(dto.getRemark() != null) {
//            payOrderToUpdate.setRemark(dto.getRemark());
//        }
        if (dto.getRemark() != null && !dto.getRemark().trim().isEmpty()) {
            String originRemark = payOrder.getRemark() != null ? payOrder.getRemark() + " | " : "";
            payOrderToUpdate.setRemark(originRemark + "【作废备注】" + dto.getRemark().trim());
        }
        this.updateById(payOrderToUpdate);
        // 5. 若付款单关联了运单，则更新运单的付款状态为未支付
        if (payOrder.getWaybillId() != null) {
            this.updateWaybillPayStatus(payOrder.getWaybillId());
        }
        return payOrder.getPayOrderId();
    }

    // TODO 3: oilCardRecharge(OilCardRechargeDTO dto)

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long oilCardRecharge(OilCardRechargeDTO dto) {
        if (dto == null || dto.getPayOrderId() == null) {
            throw new IllegalArgumentException("付款单ID不能为空");
        }

        Long payOrderId = dto.getPayOrderId();
        TPayOrder payOrder = this.getById(payOrderId);
        if (payOrder == null) {
            throw new IllegalArgumentException("油卡充值申请单不存在");
        }

        // 1. 单据状态校验：必须审核通过(3)，且不能是已支付(20)
        if (!Integer.valueOf(PayOrderAuditStatus.APPROVED).equals(payOrder.getAuditStatus())) {
            throw new IllegalStateException("只能对审核通过的单据进行充值");
        }
        if (PayOrderStatusEnum.PAID.equalsValue(payOrder.getPayOrderStatus())) {
            throw new IllegalStateException("该单据已经充值，无法再次充值");
        }
        if (payOrder.getOilCardId() == null) {
            throw new IllegalArgumentException("付款单未绑定油卡");
        }

        // 2. 油卡校验：必须存在、未删除，且不能是主卡（type == 1）
        TOilCard oilCard = oilCardMapper.selectById(payOrder.getOilCardId());
        if (oilCard == null || Boolean.TRUE.equals(oilCard.getDeletedFlag())) {
            throw new IllegalArgumentException("油卡信息不存在或已被删除");
        }
        if (Integer.valueOf(1).equals(oilCard.getType())) {
            throw new IllegalArgumentException("主卡不允许进行分配充值");
        }

        // 3. 第①步写库：更新油卡持卡人、持卡车、持卡时间及余额
        BigDecimal changeAmount = payOrder.getPayableTotalAmount() != null
                ? payOrder.getPayableTotalAmount() : BigDecimal.ZERO;
        BigDecimal beforeBalance = oilCard.getBalance() != null
                ? oilCard.getBalance() : BigDecimal.ZERO;
        BigDecimal afterBalance = beforeBalance.add(changeAmount);

        TOilCard updateOilCard = new TOilCard();
        updateOilCard.setOilCardId(oilCard.getOilCardId());
        updateOilCard.setUseDriverId(payOrder.getDriverId());
        updateOilCard.setUseVehicleId(payOrder.getVehicleId());
        updateOilCard.setUseTime(LocalDateTime.now());
        updateOilCard.setBalance(afterBalance);
        oilCardMapper.updateById(updateOilCard);

        // 4. 第②步写库：生成流水号，写入油卡余额变动记录表
        String serialNo = "OCB" + System.currentTimeMillis() + String.format("%04d", (int) (Math.random() * 10000));
        LocalDateTime rechargeTime = dto.getRechargeTime() != null
                ? dto.getRechargeTime().toInstant().atZone(ZoneId.systemDefault()).toLocalDateTime()
                : LocalDateTime.now();

        TOilCardBalanceRecord record = new TOilCardBalanceRecord();
        record.setBalanceRecordNo(serialNo);
        record.setOilCardId(oilCard.getOilCardId());
        record.setOilCardType(oilCard.getType());
        record.setRecordType(1);
        record.setRecordTypeDesc("充值分配");
        record.setBeforeBalance(beforeBalance);
        record.setChangeBalance(changeAmount);
        record.setAfterBalance(afterBalance);
        record.setRemark(payOrder.getRemark());
        record.setTransactionTime(rechargeTime);
        record.setCreateUserId(payOrder.getCreateUserId());
        record.setCreateUserName(payOrder.getCreateUserName());
        oilCardBalanceRecordMapper.insert(record);

        // 5. 第③步写库：更新付款单为已支付(20)，回填金额、凭证、流水号与充值时间
        TPayOrder updatePayOrder = new TPayOrder();
        updatePayOrder.setPayOrderId(payOrderId);
        updatePayOrder.setPayOrderStatus(PayOrderStatusEnum.PAID.getValue());
        updatePayOrder.setPaidTotalAmount(changeAmount);
        updatePayOrder.setAttachment(dto.getAttachment());
        updatePayOrder.setSequenceCode(serialNo);
        updatePayOrder.setPayTime(rechargeTime);
        this.updateById(updatePayOrder);

        // 6. 第④步写库：同步更新关联运单的油卡付款状态与总付款状态
        if (payOrder.getWaybillId() != null) {
            this.updateWaybillPayStatus(payOrder.getWaybillId());
        }

        log.info("付款单 [{}] 油卡充值成功，油卡 [{}] 余额 {} -> {}，流水号 [{}]",
                payOrderId, oilCard.getOilCardNo(), beforeBalance, afterBalance, serialNo);
        return payOrderId;
    }

}
