package com.zeroone.star.tmsShipper.service.TraceReviewServices;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j5.shipper.sgzj.TraceReviewQuery;
import com.zeroone.star.project.vo.j5.shipper.sgzj.TraceReviewVO;
import com.zeroone.star.tmsShipper.entity.TraceReview_sgzj;

public interface ITraceReviewService_sgzj extends IService<TraceReview_sgzj> {
    PageDTO<TraceReviewVO> queryTraceReviewPage(TraceReviewQuery query);
}
