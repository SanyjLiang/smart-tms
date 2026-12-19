package com.zeroone.star.project.j5.ap.GetPayListApis;

import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.ap.TwT.PayOrderDetailVO;

/**
 * <p>
 * 描述：获取付款单详细信息接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * <p>
 * 说明：返回付款单主信息、支付信息、收款信息与费用明细；
 * 审批记录需由调用方用返回的 flowInstanceId 调「企业办公-审批列表」模块接口获取。
 * </p>
 * @author j5-ap
 * @version 1.0.0
 */
public interface GetPayOrderDetailApis {

    /**
     * 获取付款单详细信息
     *
     * @param payOrderId 付款单id
     * @return 付款单详细信息，不存在时返回失败
     */
    JsonVO<PayOrderDetailVO> getPayOrderDetail(Long payOrderId);
}
