package com.zeroone.star.tmsShipper.service.PayServices;

import com.zeroone.star.project.dto.j5.shipper.sgzj.ModifyPaymentWayDTO;
import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.tmsShipper.entity.PaymentWay_sgjz;

import java.util.List;

/**
 * <p>
 * 货主支付方式 服务类
 * </p>
 *
 * @author 闪光炸鸡
 * @since 2026-11-21
 */
public interface IPaymentWayService_sgzj extends IService<PaymentWay_sgjz> {
    /**
     * 修改银行账户
     * @param modifyPaymentWayDTO 银行账户数据
     * @return 是否修改成功
     */
    boolean modifyPaymentWay(ModifyPaymentWayDTO modifyPaymentWayDTO);

    /**
     * 删除银行账户（逻辑删除）
     * @param ids 银行账户ID集合
     * @return 是否删除成功
     */
    boolean removePaymentWay(List<Long> ids);
}
