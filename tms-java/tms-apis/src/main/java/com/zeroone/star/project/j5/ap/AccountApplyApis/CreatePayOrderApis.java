package com.zeroone.star.project.j5.ap.AccountApplyApis;

import com.zeroone.star.project.dto.j5.ap.TwT.PayOrderCreateDTO;
import com.zeroone.star.project.vo.JsonVO;

/**
 * <p>
 * 描述：新增付款单接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * <p>
 * 说明：该接口不在界面直接调用，由运单管理等其他模块在提交应付结算时调用生成付款单。
 * </p>
 * @author j5-ap
 * @version 1.0.0
 */
public interface CreatePayOrderApis {

    /**
     * 新增付款单
     *
     * @param dto 付款单信息（含支付信息、收款信息、费用明细）
     * @return 新增付款单id
     */
    JsonVO<Long> createPayOrder(PayOrderCreateDTO dto);
}
