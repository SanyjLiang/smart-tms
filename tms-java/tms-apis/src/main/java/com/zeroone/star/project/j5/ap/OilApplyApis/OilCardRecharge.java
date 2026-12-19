package com.zeroone.star.project.j5.ap.OilApplyApis;

import com.zeroone.star.project.dto.j5.ap.ayou.OilCardRechargeDTO;
import com.zeroone.star.project.vo.JsonVO;

/**
 * <p>
 * 描述：充值油卡 API 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j5-ap
 * @version 1.0.0
 */
public interface OilCardRecharge {
    /**
     * 充值油卡（对油卡类付款单执行充值）
     *
     * @param dto 充值参数（付款单ID + 充值时间 + 充值凭证）
     * @return 充值结果（付款单ID）
     */
    JsonVO<Long> oilCardRecharge(OilCardRechargeDTO dto);
}
