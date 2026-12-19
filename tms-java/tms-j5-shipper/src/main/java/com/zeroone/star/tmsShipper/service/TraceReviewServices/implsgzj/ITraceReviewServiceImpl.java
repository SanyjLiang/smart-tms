package com.zeroone.star.tmsShipper.service.TraceReviewServices.implsgzj;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j5.shipper.sgzj.TraceReviewQuery;
import com.zeroone.star.project.vo.j5.shipper.sgzj.TraceReviewVO;
import com.zeroone.star.tmsShipper.entity.TraceReview_sgzj;
import com.zeroone.star.tmsShipper.mapper.sgzjmapper.TraceReviewMapper;
import com.zeroone.star.tmsShipper.service.TraceReviewServices.ITraceReviewService_sgzj;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.List;

@Service
public class ITraceReviewServiceImpl extends ServiceImpl<TraceReviewMapper, TraceReview_sgzj>
        implements ITraceReviewService_sgzj {

    @Resource
    private MsTraceReviewMapper msTraceReviewMapper;

    @Override
    public PageDTO<TraceReviewVO> queryTraceReviewPage(TraceReviewQuery query) {
        Integer trackWay = query.getTrackWay();
        String intervieweeName = query.getIntervieweeName();
        LocalDateTime start = query.getTrackTimeStart();
        LocalDateTime end = query.getTrackTimeEnd();

        LambdaQueryWrapper<TraceReview_sgzj> conditions = Wrappers.lambdaQuery(TraceReview_sgzj.class)
                .eq(TraceReview_sgzj::getShipperId, query.getShipperId())
                .eq(trackWay != null, TraceReview_sgzj::getTrackWay, trackWay)
                .like(StringUtils.hasText(intervieweeName), TraceReview_sgzj::getIntervieweeName, intervieweeName)
                .ge(start != null, TraceReview_sgzj::getTrackTime, start)
                .le(end != null, TraceReview_sgzj::getTrackTime, end)
                .orderByDesc(TraceReview_sgzj::getTrackTime, TraceReview_sgzj::getTrackId);

        Page<TraceReview_sgzj> page = this.page(new Page<>(query.getPageIndex(), query.getPageSize()), conditions);
        List<TraceReviewVO> rows = page.getRecords().stream()
                .map(msTraceReviewMapper::traceReviewToTraceReviewVO)
                .toList();
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), rows);
    }
}
