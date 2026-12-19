package com.zeroone.star.oilcard.controller;

import com.zeroone.star.project.dto.j7.oil.oilm.UpdateConsumeAmountDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.UpdateRechargeDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j7.oil.oilm.OilAssetApis;
import com.zeroone.star.oilcard.service.OilCardTransaction;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * description:油卡资产的消耗与充值
 * <p>
 * @author melon
 * @since 2026-11-19
 */

@RestController
@RequestMapping("/oilm")
@Tag(name = "油卡资产的消耗与充值")
public class OilAssetController implements OilAssetApis {

    @Resource
    private OilCardTransaction oilCardTransaction;

    @Override
    @Operation(summary = "油卡资产增长")
    @PostMapping("/modify-oil-asset-growth")
    public JsonVO<String> updateOilAssetGrowth(@RequestBody UpdateRechargeDTO updateRechargeDTO) {
        ResultStatus resultStatus = oilCardTransaction.updateOilAssetGrowth(updateRechargeDTO);
        if(resultStatus == ResultStatus.SUCCESS)
            return JsonVO.create("充值成功", ResultStatus.SUCCESS);
        return JsonVO.create("预充值金额不足", ResultStatus.FAIL);
    }

    @Override
    @Operation(summary = "油卡资产消耗")
    @PostMapping("/modify-oil-asset-consumption")
    public JsonVO<String> updateOilAssetConsumption(@RequestBody UpdateConsumeAmountDTO updateConsumeAmountDTO) {
        ResultStatus resultStatus = oilCardTransaction.updateOilAssetConsumption(updateConsumeAmountDTO);
        if(resultStatus == ResultStatus.SUCCESS)
            return JsonVO.create("消耗成功", ResultStatus.SUCCESS);
        return JsonVO.create("余额不足", ResultStatus.FAIL);
    }
}
