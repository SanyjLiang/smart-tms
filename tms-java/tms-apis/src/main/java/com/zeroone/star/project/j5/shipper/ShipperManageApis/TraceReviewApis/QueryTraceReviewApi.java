package com.zeroone.star.project.j5.shipper.ShipperManageApis.TraceReviewApis;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j5.shipper.sgzj.TraceReviewQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.sgzj.TraceReviewVO;
import jakarta.validation.Valid;

public interface QueryTraceReviewApi {
    JsonVO<PageDTO<TraceReviewVO>> queryTraceReviewPage(@Valid TraceReviewQuery query);
}
