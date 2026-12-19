package com.zeroone.star.tmsap.service.AccountApplyServices;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.j5.ap.straw.PayOrderDTO;
import com.zeroone.star.tmsap.entity.TPayOrder;
import com.zeroone.star.tmsap.mapper.strawmapper.PayOrdersMapper;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;


@Service
public class PayOrdersService extends ServiceImpl<PayOrdersMapper, TPayOrder> {
    @Resource
    private MsPayOrdersMapper msPayOrdersMapper;

    /**
     * 批量支付付款单
     * @param payOrderDTO 付款单DTO
     */
    @Transactional
    public void payOrders(PayOrderDTO payOrderDTO) {

        // 根据orderNumbers查询订单信息
        LambdaQueryWrapper<TPayOrder> wrapper = new LambdaQueryWrapper<>();
        wrapper.in(TPayOrder::getPayOrderNumber, payOrderDTO.getOrderNumbers());
        List<TPayOrder> list = this.list(wrapper);
        //判断订单是否存在
        if (list == null || list.isEmpty()) {
            throw new RuntimeException("订单不存在");
        }
        // 将DTO公共字段（附件、流水号、付款时间）合并到查询出的订单上
        TPayOrder converted = msPayOrdersMapper.payOrderToTPayOrder(payOrderDTO);
        for (TPayOrder payOrder : list) {
            payOrder.setAttachment(converted.getAttachment());
            payOrder.setSequenceCode(converted.getSequenceCode());
            payOrder.setPayTime(converted.getPayTime());
        }
        //TODO 查询银行信息 缺少银行的实体类(但根据银行表来看，不需要扣减银行的余额)


        BigDecimal totalAmount = BigDecimal.ZERO;
        for (TPayOrder payOrder : list) {
            //TODO 将状态统一为枚举类
            //判断订单状态  NO_PAY(10, "未支付")
            if(payOrder.getPayOrderStatus() != 10)
                throw new RuntimeException("订单状态异常");
            //计算扣减金额
            totalAmount = totalAmount.add(payOrder.getPayableTotalAmount());
            //将订单状态改为已支付   PAID(20, "已支付")
            payOrder.setPayOrderStatus(20);
            //修改订单已支付金额
            payOrder.setPaidTotalAmount(payOrder.getPayableTotalAmount());
            //添加订单的修改时间
            payOrder.setUpdateTime(LocalDateTime.now());
        }
        //保存查询结果
        this.updateBatchById(list);
    }
}
