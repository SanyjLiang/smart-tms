package com.zeroone.star.project.j5.ap.AccountApplyApis;

import com.zeroone.star.project.dto.j5.ap.straw.PayOrderDTO;
import com.zeroone.star.project.vo.JsonVO;

public interface PayOrders {
    /**
     * 支付应付（支持批量）
     * @param payOrderDTO 支付订单DTO
     * @return 批量支付结果
     */
    JsonVO<String> payOrders(PayOrderDTO payOrderDTO);
}
