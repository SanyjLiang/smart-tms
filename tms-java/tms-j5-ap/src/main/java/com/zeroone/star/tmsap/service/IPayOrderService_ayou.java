package com.zeroone.star.tmsap.service;
import com.zeroone.star.project.dto.j5.ap.ayou.CancelPayDTO;
import com.zeroone.star.project.dto.j5.ap.ayou.OilCardRechargeDTO;

/**
 * <p>
 * 描述：付款单业务接口（ayou 扩展）
 * </p>
 *
 * @author ayou
 * @version 1.0.0
 */
public interface IPayOrderService_ayou {
    /**
     * 作废应付
     *
     * @param dto 作废参数（付款单ID及作废备注）
     * @return 付款单ID
     */
    Long cancelPayOrder(CancelPayDTO dto);

    /**
     * 充值油卡
     *
     * @param dto 充值参数
     * @return 付款单ID
     */
    Long oilCardRecharge(OilCardRechargeDTO dto);
}