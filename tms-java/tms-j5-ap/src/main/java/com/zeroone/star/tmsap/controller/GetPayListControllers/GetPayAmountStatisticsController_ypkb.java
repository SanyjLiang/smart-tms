package com.zeroone.star.tmsap.controller.GetPayListControllers;

import com.zeroone.star.project.j5.ap.GetPayListApis.GetPayAmountStatistics_ypkb;
import com.zeroone.star.project.query.j5.ap.GetApPageListQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.ap.ypkb.PayAmountStatisticsVO;
import com.zeroone.star.tmsap.service.GetPayListServices.PayAmountStatisticsService_ypkb;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;

@RestController
@Tag(name = "公用接口")
@RequiredArgsConstructor
public class GetPayAmountStatisticsController_ypkb implements GetPayAmountStatistics_ypkb {

    private final PayAmountStatisticsService_ypkb payAmountStatisticsService;
    @Override
    @GetMapping("/statistics")
    @Operation(summary = "获取付款单金额统计")
    public JsonVO<PayAmountStatisticsVO> getPayAmountStatistics(GetApPageListQuery query) {
        return JsonVO.success(payAmountStatisticsService.getPayAmountStatistics(query));
    }
}
