package com.zeroone.star.j7.maintain.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.j7.maintain.entity.Review;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.ReviewAddDTO;
import com.zeroone.star.project.dto.j7.maintain.ReviewDTO;
import com.zeroone.star.project.query.j7.maintain.ReviewQuery;
import com.zeroone.star.project.vo.j7.maintain.ReviewVO;

/**
 * <p>
 * 描述：审车 服务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
public interface IReviewService extends IService<Review> {

    /**
     * 分页查询审车列表
     * @param query 查询条件
     * @return 审车分页数据
     */
    PageDTO<ReviewVO> listReview(ReviewQuery query);

    /**
     * 新增审车
     * @param addDTO 新增数据
     * @return 新增记录的主键
     */
    Long addReview(ReviewAddDTO addDTO);

    /**
     * 修改审车
     * @param reviewDTO 修改数据
     * @return 被修改记录的主键
     */
    Long modifyReview(ReviewDTO reviewDTO);

    /**
     * 删除审车（逻辑删除）
     * @param reviewId 审车记录编号
     * @return 被删除记录的主键
     */
    Long removeReview(Long reviewId);
}
