package com.zeroone.star.project.j7.oil.oilm;

import com.zeroone.star.project.dto.j7.oil.oilm.UpdateConsumeAmountDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.UpdateRechargeDTO;
import com.zeroone.star.project.vo.JsonVO;

/**
 * <p>
 * description:油卡资产API接口定义
 * <p>
 * @author melon
 * @since 2026-11-19
 */

public interface OilAssetApis {

    /**
     * 油卡资产增长
     * @param updateRechargeDTO 充值DTO
     * @return 响应信息
     */
    JsonVO<String> updateOilAssetGrowth(UpdateRechargeDTO updateRechargeDTO);

    /**
     * 油卡资产消耗
     * @param updateConsumeAmountDTO 消费DTO
     * @return 响应信息
     */
    JsonVO<String> updateOilAssetConsumption(UpdateConsumeAmountDTO updateConsumeAmountDTO);

}
