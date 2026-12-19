package com.zeroone.star.j7.maintain.controller;

import com.zeroone.star.j7.maintain.service.IReviewService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.ReviewAddDTO;
import com.zeroone.star.project.dto.j7.maintain.ReviewDTO;
import com.zeroone.star.project.j7.maintain.ReviewApis;
import com.zeroone.star.project.query.j7.maintain.ReviewQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.maintain.ReviewVO;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：审车登记控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@RestController
@RequestMapping("/review")
public class ReviewController implements ReviewApis {

    @Resource
    IReviewService reviewService;

    @Override
    @PostMapping("/page/query")
    public JsonVO<PageDTO<ReviewVO>> queryReviewList(@RequestBody @Valid ReviewQuery query) {
        return JsonVO.success(reviewService.listReview(query));
    }

    @Override
    @PostMapping("/add")
    public JsonVO<Long> addReview(@RequestBody @Valid ReviewAddDTO addDTO) {
        return JsonVO.success(reviewService.addReview(addDTO));
    }

    @Override
    @PostMapping("/update")
    public JsonVO<Long> modifyReview(@RequestBody @Valid ReviewDTO reviewDTO) {
        return JsonVO.success(reviewService.modifyReview(reviewDTO));
    }

    @Override
    @GetMapping("/delete/{reviewId}")
    public JsonVO<Long> removeReview(@PathVariable("reviewId") Long reviewId) {
        return JsonVO.success(reviewService.removeReview(reviewId));
    }
}
