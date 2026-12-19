package com.zeroone.star.tmsap.service.GetPayListServices;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.j5.ap.straw.OrderVerificationDTO;
import com.zeroone.star.tmsap.entity.TPayOrder;
import com.zeroone.star.tmsap.mapper.strawmapper.VerificationOrderMapper;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.List;

@Service
public class VerificationOrderService extends ServiceImpl<VerificationOrderMapper, TPayOrder> {
    @Resource
    private MsVerificationOrderMapper msVerificationOrderMapper;

    /**
     * 核销订单
     * @param dto 订单核销DTO
     */
    @Transactional
    public void verify(OrderVerificationDTO dto) {
        // 根据orderNumbers查询订单信息
        LambdaQueryWrapper<TPayOrder> wrapper = new LambdaQueryWrapper<>();
        wrapper.in(TPayOrder::getPayOrderNumber, dto.getOrderNumbers());
        List<TPayOrder> list = this.list(wrapper);
        //判断订单是否存在
        if (list == null || list.isEmpty()) {
            throw new RuntimeException("订单不存在");
        }
        // 将DTO公共字段（附件、流水号、付款时间）合并到查询出的订单上
        TPayOrder converted = msVerificationOrderMapper.orderVerificationDtoToTPayOrder(dto);
        for (TPayOrder payOrder : list) {
            payOrder.setRemark(converted.getRemark());
            payOrder.setAttachment(converted.getAttachment());
        }
        for (TPayOrder payOrder : list) {
            //检查订单支付状态是否为已支付 PAID(20, "已支付")
            if(payOrder.getPayOrderStatus() != 20)
            {
                throw new RuntimeException("只有已支付的订单才能核销");
            }
            // 检查订单是否为未核销状态 (true,false)
            if(payOrder.getVerificationFlag() != 0){
                throw new RuntimeException("只有未核销的订单才能核销");
            }
            //检查订单是否审核通过 PASS(3, "审核通过")
            if(payOrder.getAuditStatus() != 3)
            {
                throw new RuntimeException("订单审核未通过");
            }
            //设置订单核销状态为已核销
            payOrder.setVerificationFlag(1);
            //设置订单更新时间
            payOrder.setUpdateTime(LocalDateTime.now());
        }
        this.updateBatchById(list);
    }
}
