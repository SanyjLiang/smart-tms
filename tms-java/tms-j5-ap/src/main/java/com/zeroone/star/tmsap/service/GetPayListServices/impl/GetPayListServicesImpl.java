package com.zeroone.star.tmsap.service.GetPayListServices.impl;

import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.j5.ap.TwT.PayOrderCreateDTO;
import com.zeroone.star.project.vo.j5.ap.TwT.PayOrderDetailVO;
import com.zeroone.star.tmsap.entity.TPayOrder;
import com.zeroone.star.tmsap.entity.TPayOrderCost;
import com.zeroone.star.tmsap.entity.TPayOrderPayment;
import com.zeroone.star.tmsap.entity.TPayOrderReceive;
import com.zeroone.star.tmsap.enums.PayOrderAuditResult;
import com.zeroone.star.tmsap.enums.PayOrderAuditStatus;
import com.zeroone.star.tmsap.mapper.TPayOrderCostMapper;
import com.zeroone.star.tmsap.mapper.TPayOrderMapper;
import com.zeroone.star.tmsap.mapper.TPayOrderPaymentMapper;
import com.zeroone.star.tmsap.mapper.TPayOrderReceiveMapper;
import com.zeroone.star.tmsap.service.GetPayListServices.IGetPayListService;
import org.springframework.beans.BeanUtils;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;

/**
 * <p>
 * 描述：付款单业务实现类（获取付款单、新增付款单、修改审核状态）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-ap
 * @version 1.0.0
 */
@Service
public class GetPayListServicesImpl extends ServiceImpl<TPayOrderMapper, TPayOrder> implements IGetPayListService {

    /**
     * 付款信息 Mapper
     */
    @Autowired
    private TPayOrderPaymentMapper paymentMapper;

    /**
     * 收款信息 Mapper
     */
    @Autowired
    private TPayOrderReceiveMapper receiveMapper;

    /**
     * 费用项 Mapper
     */
    @Autowired
    private TPayOrderCostMapper costMapper;

    /**
     * 获取付款单详情（主表 + 支付信息 + 收款信息 + 费用明细）
     *
     * @param payOrderId 付款单id
     * @return 付款单详情，单据不存在时返回 null，由控制层转成失败提示
     */
    @Override
    public PayOrderDetailVO getDetail(Long payOrderId) {
        // 1. 查主表，不存在直接返回 null
        TPayOrder order = this.getById(payOrderId);
        if (order == null) {
            return null;
        }
        PayOrderDetailVO vo = new PayOrderDetailVO();
        // 2. 同名字段直接拷贝主表属性到 VO
        BeanUtils.copyProperties(order, vo);

        // 3. 查一条付款信息并组装
        TPayOrderPayment payment = paymentMapper.selectOne(new QueryWrapper<TPayOrderPayment>()
                .eq("pay_order_id", payOrderId));
        if (payment != null) {
            PayOrderDetailVO.PaymentVO paymentVO = new PayOrderDetailVO.PaymentVO();
            BeanUtils.copyProperties(payment, paymentVO);
            vo.setPayment(paymentVO);
        }

        // 4. 查一条收款信息并组装
        TPayOrderReceive receive = receiveMapper.selectOne(new QueryWrapper<TPayOrderReceive>()
                .eq("pay_order_id", payOrderId));
        if (receive != null) {
            PayOrderDetailVO.ReceiveVO receiveVO = new PayOrderDetailVO.ReceiveVO();
            BeanUtils.copyProperties(receive, receiveVO);
            vo.setReceive(receiveVO);
        }

        // 5. 查费用项列表并逐条组装
        List<TPayOrderCost> costs = costMapper.selectList(new QueryWrapper<TPayOrderCost>()
                .eq("pay_order_id", payOrderId));
        List<PayOrderDetailVO.CostItemVO> costItemVOs = new ArrayList<>();
        for (TPayOrderCost cost : costs) {
            PayOrderDetailVO.CostItemVO costItemVO = new PayOrderDetailVO.CostItemVO();
            BeanUtils.copyProperties(cost, costItemVO);
            costItemVOs.add(costItemVO);
        }
        vo.setCostItems(costItemVOs);

        return vo;
    }

    /**
     * 新增付款单（保存主表及付款、收款、费用项明细）
     *
     * @param dto 付款单信息（含支付信息、收款信息、费用明细）
     * @return 新建付款单id
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long createPayOrder(PayOrderCreateDTO dto) {
        // 1. 拷贝请求参数到主表实体，并补全新建单据的默认字段
        TPayOrder order = new TPayOrder();
        BeanUtils.copyProperties(dto, order);
        order.setPaidTotalAmount(BigDecimal.ZERO);   // 已支付总额初始为 0
        order.setAuditStatus(1);                      // 初始审核状态：待审核
        order.setPayOrderStatus(10);                  // 初始付款单状态
        order.setVerificationFlag(0);                 // 初始未核销
        order.setPayOrderNumber(generateOrderNumber());
        // 2. 保存主表，MyBatis-Plus 回填主键
        this.save(order);
        Long payOrderId = order.getPayOrderId();

        // 3. 有付款信息则插入，外键挂到新建的付款单id
        PayOrderCreateDTO.PaymentDTO payment = dto.getPayment();
        if (payment != null) {
            TPayOrderPayment paymentEntity = new TPayOrderPayment();
            BeanUtils.copyProperties(payment, paymentEntity);
            paymentEntity.setPayOrderId(payOrderId);
            paymentMapper.insert(paymentEntity);
        }

        // 4. 有收款信息则插入
        PayOrderCreateDTO.ReceiveDTO receive = dto.getReceive();
        if (receive != null) {
            TPayOrderReceive receiveEntity = new TPayOrderReceive();
            BeanUtils.copyProperties(receive, receiveEntity);
            receiveEntity.setPayOrderId(payOrderId);
            receiveMapper.insert(receiveEntity);
        }

        // 5. 有费用项列表则逐条插入，费用项继承主单的运单id
        List<PayOrderCreateDTO.CostItemDTO> costItems = dto.getCostItems();
        if (costItems != null && !costItems.isEmpty()) {
            for (PayOrderCreateDTO.CostItemDTO item : costItems) {
                TPayOrderCost costEntity = new TPayOrderCost();
                BeanUtils.copyProperties(item, costEntity);
                costEntity.setPayOrderId(payOrderId);
                costEntity.setWaybillId(dto.getWaybillId());
                costMapper.insert(costEntity);
            }
        }

        return payOrderId;
    }

    /**
     * 修改付款单审核状态（审批流回调及其他模块调用）
     *
     * @param payOrderId  付款单id
     * @param auditStatus 目标审核状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销
     * @return 处理结果，用于控制层区分成功与具体失败原因（单据不存在/状态不合法/流转不允许/并发冲突）
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public PayOrderAuditResult updateAuditStatus(Long payOrderId, Integer auditStatus) {
        // 1. 入参非空校验
        if (payOrderId == null || auditStatus == null) {
            return PayOrderAuditResult.PARAM_INVALID;
        }
        // 2. 单据是否存在
        TPayOrder order = this.getById(payOrderId);
        if (order == null) {
            return PayOrderAuditResult.NOT_FOUND;
        }
        Integer currentStatus = order.getAuditStatus();
        // 3. 审批流可能重复回调，目标状态与当前一致时按幂等处理直接返回成功
        if (auditStatus.equals(currentStatus)) {
            return PayOrderAuditResult.SUCCESS;
        }
        // 4. 目标状态取值是否合法（1/2/3/4/5/9）
        if (!PayOrderAuditStatus.isValid(auditStatus)) {
            return PayOrderAuditResult.INVALID_STATUS;
        }
        // 5. 当前状态是否允许流转到目标状态
        if (!PayOrderAuditStatus.canTransfer(currentStatus, auditStatus)) {
            return PayOrderAuditResult.ILLEGAL_TRANSITION;
        }
        // 6. 带上“当前状态”作为更新条件做乐观更新，避免并发下互相覆盖；
        //    再用影响行数判断是否真的改成功，未命中说明状态已被其他请求修改
        boolean updated = this.update(new LambdaUpdateWrapper<TPayOrder>()
                .eq(TPayOrder::getPayOrderId, payOrderId)
                .eq(TPayOrder::getAuditStatus, currentStatus)
                .set(TPayOrder::getAuditStatus, auditStatus));
        return updated ? PayOrderAuditResult.SUCCESS : PayOrderAuditResult.CONFLICT;
    }

    /**
     * 生成付款单号：PO + 年月日时分秒 + 4位随机数
     *
     * @return 付款单号
     */
    private String generateOrderNumber() {
        return "PO" + LocalDateTime.now().format(DateTimeFormatter.ofPattern("yyyyMMddHHmmss"))
                + String.format("%04d", new Random().nextInt(10000));
    }
}
