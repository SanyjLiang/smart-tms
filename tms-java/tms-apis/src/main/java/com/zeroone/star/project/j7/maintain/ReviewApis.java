package com.zeroone.star.project.j7.maintain;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.ReviewAddDTO;
import com.zeroone.star.project.dto.j7.maintain.ReviewDTO;
import com.zeroone.star.project.query.j7.maintain.ReviewQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.maintain.ReviewVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;

/**
 * <p>
 * 描述：审车登记接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Tag(name = "审车登记", description = "车辆审车登记相关接口")
public interface ReviewApis {

    /**
     * 分页条件查询审车列表，查询条件通过请求体传递
     * POST /review/page/query
     * @param query 查询条件
     * @return 审车分页数据
     */
    @Operation(summary = "分页条件查询审车列表")
    JsonVO<PageDTO<ReviewVO>> queryReviewList(ReviewQuery query);

    /**
     * 新增审车
     * POST /review/add
     * @param addDTO 新增数据
     * @return 新增记录的主键
     */
    @Operation(summary = "新增审车")
    JsonVO<Long> addReview(ReviewAddDTO addDTO);

    /**
     * 修改审车记录
     * POST /review/update
     * @param reviewDTO 修改数据
     * @return 被修改记录的主键
     */
    @Operation(summary = "修改审车记录")
    JsonVO<Long> modifyReview(ReviewDTO reviewDTO);

    /**
     * 删除审车（逻辑删除）
     * GET /review/delete/{reviewId}
     * @param reviewId 审车记录编号
     * @return 被删除记录的主键
     */
    @Operation(summary = "删除审车")
    JsonVO<Long> removeReview(Long reviewId);
}
