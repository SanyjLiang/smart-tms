package com.zeroone.star.tmsShipper.controller.TraceReviewControllers;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.TraceReviewApis.QueryTraceReviewApi;
import com.zeroone.star.project.query.j5.shipper.sgzj.TraceReviewQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.sgzj.TraceReviewVO;
import com.zeroone.star.tmsShipper.service.TraceReviewServices.*;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.ModelAttribute;
import org.springframework.web.bind.annotation.RestController;

import java.time.LocalDateTime;

@RestController
@Tag(name = "跟进记录")
public class TraceReviewController_sgzj implements QueryTraceReviewApi {
    @Resource
    private ITraceReviewService_sgzj traceReviewService;
    @GetMapping("/track-query-page")
    @Operation(summary = "获取货主跟进记录（条件+分页）")
    public JsonVO<PageDTO<TraceReviewVO>> queryTraceReviewPage(@Valid @ModelAttribute TraceReviewQuery query) {
        LocalDateTime start = query.getTrackTimeStart();
        LocalDateTime end = query.getTrackTimeEnd();
        if (start != null && end != null && start.isAfter(end)) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "跟进开始时间不能晚于跟进结束时间");
        }
        return JsonVO.success(traceReviewService.queryTraceReviewPage(query));
    }
}
