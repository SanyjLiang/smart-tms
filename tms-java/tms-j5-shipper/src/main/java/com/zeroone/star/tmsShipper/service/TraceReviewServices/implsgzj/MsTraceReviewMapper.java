package com.zeroone.star.tmsShipper.service.TraceReviewServices.implsgzj;

import com.zeroone.star.project.vo.j5.shipper.sgzj.TraceReviewVO;
import com.zeroone.star.tmsShipper.entity.TraceReview_sgzj;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsTraceReviewMapper {
    TraceReviewVO traceReviewToTraceReviewVO(TraceReview_sgzj traceReview);
}
