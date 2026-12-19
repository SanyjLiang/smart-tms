package com.zeroone.star.project.j5.ap.UserPayApis;

import com.zeroone.star.project.dto.j5.ap.ayou.CancelPayDTO;
import com.zeroone.star.project.vo.JsonVO;


public interface CancelPay {
    //作废应付
    JsonVO<Long> cancelPayOrder(CancelPayDTO dto);
}
