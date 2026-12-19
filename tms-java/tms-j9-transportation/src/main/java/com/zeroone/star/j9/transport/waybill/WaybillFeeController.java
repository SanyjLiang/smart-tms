package com.zeroone.star.j9.transport.waybill;

import com.zeroone.star.project.dto.j9.waybill.WaybillCostDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillCashSettleDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillOilCardSettleDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j9.waybill.WaybillFeeApis;
import com.zeroone.star.project.query.j9.waybill.WaybillPageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillFeeDetailVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillFeeStatisticsVO;
import com.zeroone.star.j9.transport.waybill.service.WaybillFeeService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.*;

@RestController
@RequestMapping("/waybill")
@Tag(name = "运单费用", description = "运单费用与结算接口")
public class WaybillFeeController implements WaybillFeeApis {
    // 费用明细、费用统计、修改费用、提交结算、油卡结算

    @Resource
    private WaybillFeeService waybillFeeService;

    @GetMapping("/cost/detail/{waybillId}")
    @Operation(summary = "获取运单费用详情")
    @Override
    public JsonVO<WaybillFeeDetailVO> queryWaybillFeeDetail(@PathVariable("waybillId") Long waybillId) {
        if (waybillId == null || waybillId <= 0) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "运单ID必须大于0");
        }
        WaybillFeeDetailVO detail = waybillFeeService.getWaybillFeeDetail(waybillId);
        if (detail == null) {
            return JsonVO.create(null, ResultStatus.FAIL.getCode(), "运单不存在");
        }
        return JsonVO.success(detail);
    }

    @PostMapping("/count-fee-statistics")
    @Operation(summary = "统计运单费用")
    @Override
    public JsonVO<WaybillFeeStatisticsVO> countWaybillFeeStatistics(@Valid @RequestBody WaybillPageQuery query) {
        return JsonVO.success(waybillFeeService.countWaybillFeeStatistics(query));
    }
    @Operation(summary = "修改费用",
            description = "提交运单的应收、应付费用明细")
    @PutMapping("/modify-cost")
    @Override
    public JsonVO<String> modifyCost(@RequestBody @Valid WaybillCostDTO dto) {
        waybillFeeService.modifyCost(dto);
        return JsonVO.success("费用修改成功");
    }
    @Operation(summary = "提交应付结算（现金费用结算）",
            description = "发起现金结算申请，不执行实际付款")
    @PostMapping("/add-cash-settlement")
    @Override
    public JsonVO<String> addCashSettlement(@RequestBody @Valid WaybillCashSettleDTO dto) {
        waybillFeeService.addCashSettlement(dto);
        return JsonVO.success("现金结算申请已提交");
    }
    @Operation(summary = "油卡充值申请",
            description = "发起油卡结算申请，不执行实际充值")
    @PostMapping("/add-oil-card-settlement")
    @Override
    public JsonVO<String> addOilCardSettlement(@RequestBody @Valid WaybillOilCardSettleDTO dto) {
        waybillFeeService.addOilCardSettlement(dto);
        return JsonVO.success("油卡充值申请已提交");
    }
}
