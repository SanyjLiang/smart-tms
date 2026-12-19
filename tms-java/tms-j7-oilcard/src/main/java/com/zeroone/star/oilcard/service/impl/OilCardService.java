package com.zeroone.star.oilcard.service.impl;


import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.j7.oil.oilm.OilCardDistributeDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.OilCardPlanDTO;
import com.zeroone.star.oilcard.entity.OilCardBalanceRecordDO;
import com.zeroone.star.oilcard.entity.OilCardDO;
import com.zeroone.star.oilcard.mapper.OilCardBalanceRecordMapper;
import com.zeroone.star.oilcard.mapper.OilCardMapper;
import com.zeroone.star.oilcard.service.OilCardAccess;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.Objects;

@Service
@RequiredArgsConstructor
public class OilCardService {
    //主卡类型
    private static final int MASTER = 1;
    //最大计划充值金额
    private static final BigDecimal MAX_REQUEST_AMOUNT = new BigDecimal("999999.99");
    //最大余额
    private static final BigDecimal MAX_MONEY = new BigDecimal("999999.99");

    private final OilCardMapper oilCardMapper;
    private final OilCardAccess access;

    private static final int SLAVE = 2;
    private static final int DISTRIBUTE = 6;
    private final OilCardBalanceRecordMapper balanceRecordMapper;

    @Transactional
    public void updatePlanRechargeAmount(OilCardPlanDTO dto) {
        //校验参数
        if (dto == null || dto.getOilCardId() == null || dto.getPreRechargeAmount() == null) {
            throw new RechargeException("请填写有效的主卡ID");
        }
        //获取计划充值金额
        BigDecimal amount = dto.getPreRechargeAmount();
        if (amount == null || amount.signum() <= 0) {  //大于0，signum()就是1
            throw new RechargeException("计划充值金额必须大于0");
        }
        if (amount.stripTrailingZeros().scale() > 2) {
            //`stripTrailingZeros()`：去掉末尾多余的 0，`scale()`：小数位数
            throw new RechargeException("计划充值金额最多保留2位小数");
        }
        if(amount.compareTo(MAX_REQUEST_AMOUNT) > 0) {
            throw new RechargeException("计划充值金额超出单笔上限");
        }

        //校验油卡是否存在
        long id = dto.getOilCardId();
        OilCardAccess.Operator operator = getCurrentOperator();
        OilCardDO card = oilCardMapper.selectForUpdate(id);
        checkCard(card,MASTER,operator);

        // 已是目标值，不用再写一次。
        if (card.getPreRechargeAmount().compareTo(amount) == 0) {
            return;
        }
        if (oilCardMapper.updatePlanRechargeAmount(id, amount) != 1) {
            throw new RechargeException("计划充值金额更新失败");
        }
    }

    @Transactional
    //计划充值金额增量更新
    public void updatePlanRechargeAmountByIncrement(OilCardPlanDTO dto){

        if (dto == null || dto.getOilCardId() == null || dto.getOilCardId() <= 0) {
            throw new RechargeException("请填写有效的主卡ID");
        }
        BigDecimal amount = dto.getPreRechargeAmount();
        if (amount == null) {
            throw new RechargeException("请填写计划充值金额");
        }
        if (amount.signum() <= 0) {
            throw new RechargeException("计划充值金额必须大于0");
        }
        if (amount.stripTrailingZeros().scale() > 2) {
            throw new RechargeException("计划充值金额最多保留2位小数");
        }
        if (amount.compareTo(MAX_REQUEST_AMOUNT) > 0) {
            throw new RechargeException("计划充值金额超出单笔上限");
        }

        long id = dto.getOilCardId();
        OilCardAccess.Operator operator = getCurrentOperator();
        OilCardDO card = oilCardMapper.selectForUpdate(id);
        checkCard(card, MASTER, operator);

        if (card.getPreRechargeAmount().add(amount).compareTo(MAX_MONEY) > 0) {
            throw new RechargeException("累加后的计划充值金额超出上限");
        }
        if (oilCardMapper.updatePlanRechargeAmountByIncrement(id, amount) != 1) {
            throw new RechargeException("计划充值金额更新失败");
        }
    }

    //获取当前操作人
    private OilCardAccess.Operator getCurrentOperator() {
        OilCardAccess.Operator operator = access.currentOperator();
        if (operator == null || operator.enterpriseId() <= 0 || operator.userId() <= 0) {
            throw new RechargeException("未获取有效的油卡操作权限");
        }
        return operator;
    }

    //校验油卡是否存在
    private void checkCard(OilCardDO card, int expectedType, OilCardAccess.Operator operator) {
        if (card == null || !Integer.valueOf(0).equals(card.getDeletedFlag())
                || !Objects.equals(card.getEnterpriseId(), operator.enterpriseId())) {
            throw new RechargeException("油卡不存在");
        }
        if (!Integer.valueOf(0).equals(card.getDisabledFlag())) {
            throw new RechargeException("油卡已禁用");
        }
        if (!Integer.valueOf(expectedType).equals(card.getType())) {
            if (expectedType == MASTER) {
                throw new RechargeException("只能操作主卡");
            }
            throw new RechargeException("请选择副卡");
        }
    }

    @Transactional
    public void updateBalanceBySlavaCardDistribution(OilCardDistributeDTO dto) {
        if (dto == null || dto.getOilCardId() == null || dto.getOilCardId() <= 0) {
            throw new RechargeException("请填写有效的副卡ID");
        }

        BigDecimal amount = dto.getChangeAmount();
        if (amount == null || amount.signum() <= 0) {
            throw new RechargeException("分配金额必须大于0");
        }
        if (amount.stripTrailingZeros().scale() > 2) {
            throw new RechargeException("分配金额最多保留2位小数");
        }
        if (amount.compareTo(MAX_REQUEST_AMOUNT) > 0) {
            throw new RechargeException("分配金额超出单笔上限");
        }
        String remark = dto.getRemark();
        if (remark != null && remark.codePointCount(0, remark.length()) > 200) {
            throw new RechargeException("备注最多200字符");
        }


        long slaveId = dto.getOilCardId();
        OilCardAccess.Operator operator = getCurrentOperator();
        //找到副卡
        OilCardDO foundSlave = oilCardMapper.selectDoById(slaveId);
        //校验副卡是否存在
        checkCard(foundSlave, SLAVE, operator);
        Long masterId = foundSlave.getMasterOilCardId();
        if (masterId == null || masterId <= 0 || masterId == slaveId) {
            throw new RechargeException("副卡未关联有效主卡");
        }

        // 所有分配按同一顺序锁：先主卡，后副卡。
        OilCardDO master = oilCardMapper.selectForUpdate(masterId);
        //校验主卡是否存在
        checkCard(master, MASTER, operator);
        //找到副卡
        OilCardDO slave = oilCardMapper.selectForUpdate(slaveId);
        checkCard(slave, SLAVE, operator);
        if (!Objects.equals(slave.getMasterOilCardId(), masterId)) {
            throw new RechargeException("主副卡关联已变更，请重试");
        }
        //subtract从主卡余额中减去分配金额，得到主卡新余额
        BigDecimal masterAfter = master.getBalance().subtract(amount);
        //add从副卡余额中加上分配金额，得到副卡新余额
        BigDecimal slaveAfter = slave.getBalance().add(amount);
        if (masterAfter.signum() < 0) {
            throw new RechargeException("主卡余额不足");
        }
        if (slaveAfter.compareTo(MAX_MONEY) > 0) {
            throw new RechargeException("副卡余额超出上限");
        }

        //Idworker是一个基于雪花算法的ID生成器，用于生成全局唯一的ID
        //生成流水记录id号
        long masterRecordId = IdWorker.getId();
        long slaveRecordId = IdWorker.getId();
        LocalDateTime at = LocalDateTime.now();

        if (oilCardMapper.updateBalance(masterId, masterAfter) != 1) {
            throw new RechargeException("主卡余额更新失败");
        }
        if (oilCardMapper.updateBalance(slaveId, slaveAfter) != 1) {
            throw new RechargeException("副卡余额更新失败");
        }
        if (balanceRecordMapper.insert(distributionRecord(
                masterRecordId, slaveRecordId, master, amount.negate(), masterAfter, at, operator, remark, DISTRIBUTE, "分配副卡")) != 1) {
            throw new RechargeException("主卡流水写入失败");
        }
        if (balanceRecordMapper.insert(distributionRecord(
                slaveRecordId, masterRecordId, slave, amount, slaveAfter, at, operator, remark, DISTRIBUTE, "分配副卡")) != 1) {
            throw new RechargeException("副卡流水写入失败");
        }

    }

    //圈回记录类型
    private static final int RECALL = 7;

    /**
     * 圈回：将副卡余额转回关联主卡；挂失圈回时全额转回并禁用副卡
     *
     * @param dto          副卡 ID 与金额（挂失圈回时金额忽略，按全额圈回）
     * @param disableSlave true=挂失圈回（全额圈回并禁用副卡）
     */
    @Transactional
    public void recallFromSlaveCard(OilCardDistributeDTO dto, boolean disableSlave) {
        if (dto == null || dto.getOilCardId() == null || dto.getOilCardId() <= 0) {
            throw new RechargeException("请填写有效的副卡ID");
        }
        BigDecimal recallAmount = dto.getChangeAmount();
        if (!disableSlave) {
            if (recallAmount == null || recallAmount.signum() <= 0) {
                throw new RechargeException("圈回金额必须大于0");
            }
            if (recallAmount.stripTrailingZeros().scale() > 2) {
                throw new RechargeException("圈回金额最多保留2位小数");
            }
            if (recallAmount.compareTo(MAX_REQUEST_AMOUNT) > 0) {
                throw new RechargeException("圈回金额超出单笔上限");
            }
        }
        String remark = dto.getRemark();
        if (remark != null && remark.codePointCount(0, remark.length()) > 200) {
            throw new RechargeException("备注最多200字符");
        }

        long slaveId = dto.getOilCardId();
        OilCardAccess.Operator operator = getCurrentOperator();
        //先按普通查询找到副卡，再按固定顺序加锁：先主卡后副卡，与分配副卡保持一致避免死锁
        OilCardDO foundSlave = oilCardMapper.selectDoById(slaveId);
        checkCard(foundSlave, SLAVE, operator);
        Long masterId = foundSlave.getMasterOilCardId();
        if (masterId == null || masterId <= 0 || masterId == slaveId) {
            throw new RechargeException("副卡未关联有效主卡");
        }
        OilCardDO master = oilCardMapper.selectForUpdate(masterId);
        checkCard(master, MASTER, operator);
        OilCardDO slave = oilCardMapper.selectForUpdate(slaveId);
        checkCard(slave, SLAVE, operator);
        if (!Objects.equals(slave.getMasterOilCardId(), masterId)) {
            throw new RechargeException("主副卡关联已变更，请重试");
        }

        //挂失圈回按全额圈回
        BigDecimal amount = disableSlave ? slave.getBalance() : recallAmount;
        BigDecimal slaveAfter = slave.getBalance().subtract(amount);
        BigDecimal masterAfter = master.getBalance().add(amount);
        if (slaveAfter.signum() < 0) {
            throw new RechargeException("副卡余额不足");
        }
        if (masterAfter.compareTo(MAX_MONEY) > 0) {
            throw new RechargeException("主卡余额超出上限");
        }

        long slaveRecordId = IdWorker.getId();
        long masterRecordId = IdWorker.getId();
        LocalDateTime at = LocalDateTime.now();
        String desc = disableSlave ? "挂失圈回" : "圈回";

        if (oilCardMapper.updateBalance(slaveId, slaveAfter) != 1) {
            throw new RechargeException("副卡余额更新失败");
        }
        if (oilCardMapper.updateBalance(masterId, masterAfter) != 1) {
            throw new RechargeException("主卡余额更新失败");
        }
        if (balanceRecordMapper.insert(distributionRecord(
                slaveRecordId, masterRecordId, slave, amount.negate(), slaveAfter, at, operator, remark, RECALL, desc)) != 1) {
            throw new RechargeException("副卡流水写入失败");
        }
        if (balanceRecordMapper.insert(distributionRecord(
                masterRecordId, slaveRecordId, master, amount, masterAfter, at, operator, remark, RECALL, desc)) != 1) {
            throw new RechargeException("主卡流水写入失败");
        }
        //挂失圈回最后禁用副卡
        if (disableSlave && oilCardMapper.disableById(slaveId) != 1) {
            throw new RechargeException("副卡禁用失败");
        }
    }

    //分配/圈回流水记录
    private OilCardBalanceRecordDO distributionRecord(
            long id, long relatedId, OilCardDO card, BigDecimal change, BigDecimal after,
            LocalDateTime at, OilCardAccess.Operator operator, String remark, int recordType, String recordTypeDesc) {
        var record = new OilCardBalanceRecordDO();
        record.setBalanceRecordId(id);
        record.setRelatedRecordId(relatedId);
        record.setBalanceRecordNo("YK" + id);
        record.setOilCardId(card.getOilCardId());
        record.setOilCardType(card.getType());
        record.setRecordType(recordType);
        record.setRecordTypeDesc(recordTypeDesc);
        record.setBeforeBalance(card.getBalance());
        record.setChangeBalance(change);
        record.setAfterBalance(after);
        record.setRemark(remark);
        record.setTransactionTime(at);
        record.setCreateUserId(operator.userId());
        record.setCreateUserName(operator.userName());
        return record;
    }

    /**
     * 获取油卡交易记录（按油卡、交易类型、时间范围分页查询）
     */
    public Page<OilCardBalanceRecordDO> queryRecords(long oilCardId, Integer recordType,
                                                     LocalDateTime startTime, LocalDateTime endTime,
                                                     long pageIndex, long pageSize) {
        LambdaQueryWrapper<OilCardBalanceRecordDO> wrapper = new LambdaQueryWrapper<>();
        wrapper.eq(OilCardBalanceRecordDO::getOilCardId, oilCardId);
        if (recordType != null) {
            wrapper.eq(OilCardBalanceRecordDO::getRecordType, recordType);
        }
        if (startTime != null) {
            wrapper.ge(OilCardBalanceRecordDO::getTransactionTime, startTime);
        }
        if (endTime != null) {
            wrapper.le(OilCardBalanceRecordDO::getTransactionTime, endTime);
        }
        wrapper.orderByDesc(OilCardBalanceRecordDO::getTransactionTime)
                .orderByDesc(OilCardBalanceRecordDO::getBalanceRecordId);
        return balanceRecordMapper.selectPage(new Page<>(pageIndex <= 0 ? 1 : pageIndex,
                pageSize <= 0 ? 10 : pageSize), wrapper);
    }

    //计划充值金额更新失败异常
    public static class RechargeException extends RuntimeException {
        public RechargeException(String message) {
            super(message);
        }
    }
}


