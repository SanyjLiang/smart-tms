package com.zeroone.star.oilcard.service;


import com.zeroone.star.project.dto.j7.oil.oilm.UpdateConsumeAmountDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.UpdateRechargeDTO;
import com.zeroone.star.project.enums.ResultStatus;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;

/**
 * <p>
 * description:油卡资产消耗与充值服务接口
 * <p>
 * @author melon
 * @since 2026-11-19
 */
@Tag(name = "油卡资产消耗与充值的服务接口")
public interface OilCardTransaction {

    /**
     * 油卡资产增长
     * @param updateRechargeDTO 充值DTO
     * @return 响应状态信息
     */
    @Operation(summary = "油卡资产增长")
    ResultStatus updateOilAssetGrowth(UpdateRechargeDTO updateRechargeDTO);

    /**
     * 油卡资产消耗
     * @param updateConsumeAmountDTO 消费DTO
     * @return 响应状态信息
     */
    @Operation(summary = "油卡资产消耗")
    ResultStatus updateOilAssetConsumption(UpdateConsumeAmountDTO updateConsumeAmountDTO);

}
