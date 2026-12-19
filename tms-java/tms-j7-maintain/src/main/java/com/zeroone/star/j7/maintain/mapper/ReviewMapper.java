package com.zeroone.star.j7.maintain.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j7.maintain.entity.Review;
import com.zeroone.star.project.query.j7.maintain.ReviewQuery;
import com.zeroone.star.project.vo.j7.maintain.ReviewVO;
import org.apache.ibatis.annotations.Param;

/**
 * <p>
 * 描述：审车 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
public interface ReviewMapper extends BaseMapper<Review> {

    /**
     * 分页查询审车列表，同时带出车辆号
     * @param page  分页参数
     * @param query 查询条件
     * @return 审车分页数据
     */
    Page<ReviewVO> selectReviewPage(@Param("page") Page<ReviewVO> page, @Param("query") ReviewQuery query);
}
