package com.zeroone.star.project.j5.ap.GetPayListApis;

import com.zeroone.star.project.dto.j5.ap.straw.OrderVerificationDTO;
import com.zeroone.star.project.vo.JsonVO;

public interface VerificationOrder {
    /**
     * 核销付款单（支持批量）
     * @param orderVerificationDTO 核销付款单DTO
     * @return 批量核销结果
     */
    JsonVO<String> verificationOrder(OrderVerificationDTO orderVerificationDTO);
}
