package com.zeroone.star.tmsShipper.service.PayServices.implsgzj;

import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.j5.shipper.sgzj.ModifyPaymentWayDTO;
import com.zeroone.star.tmsShipper.entity.PaymentWay_sgjz;
import com.zeroone.star.tmsShipper.mapper.sgzjmapper.PaymentWayMapper;
import com.zeroone.star.tmsShipper.service.PayServices.IPaymentWayService_sgzj;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.List;

/**
 * <p>
 * 货主支付方式 服务实现类
 * </p>
 *
 * @author 闪光炸鸡
 * @since 2026-11-21
 */
@Service
public class PaymentWayServiceImpl extends ServiceImpl<PaymentWayMapper, PaymentWay_sgjz> implements IPaymentWayService_sgzj {
    @Resource
    private MsPaymentWayMapper msPaymentWayMapper;

    /**
     * 修改银行账户。
     * 若将当前账户设为默认，会先取消同一货主下其他账户的默认标记。
     * @param modifyPaymentWayDTO 修改银行账户入参，账户ID必填
     * @return 是否修改成功
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public boolean modifyPaymentWay(ModifyPaymentWayDTO modifyPaymentWayDTO) {
        PaymentWay_sgjz db = this.getById(modifyPaymentWayDTO.getPaymentWayId());
        if (db == null) {
            return false;
        }
        PaymentWay_sgjz paymentWay = msPaymentWayMapper.modifyPaymentWayDtoToPaymentWay(modifyPaymentWayDTO);
        // 设为默认时，先取消同货主其他账户的默认标记
        if (Integer.valueOf(1).equals(modifyPaymentWayDTO.getDefaultFlag())) {
            LambdaUpdateWrapper<PaymentWay_sgjz> wrapper = new LambdaUpdateWrapper<>();
            wrapper.eq(PaymentWay_sgjz::getShipperId, db.getShipperId())
                    .ne(PaymentWay_sgjz::getPaymentWayId, modifyPaymentWayDTO.getPaymentWayId())
                    .set(PaymentWay_sgjz::getDefaultFlag, 0);
            this.update(wrapper);
        }
        return this.updateById(paymentWay);
    }

    @Override
    public boolean removePaymentWay(List<Long> ids) {
        if (ids == null || ids.isEmpty()) {
            return false;
        }
        return this.removeByIds(ids);
    }
}
