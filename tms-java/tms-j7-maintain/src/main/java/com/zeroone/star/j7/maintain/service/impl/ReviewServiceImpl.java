package com.zeroone.star.j7.maintain.service.impl;

import cn.hutool.core.bean.BeanUtil;
import cn.hutool.core.convert.Convert;
import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j7.maintain.entity.Review;
import com.zeroone.star.j7.maintain.mapper.ReviewMapper;
import com.zeroone.star.j7.maintain.service.IReviewService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.ReviewAddDTO;
import com.zeroone.star.project.dto.j7.maintain.ReviewDTO;
import com.zeroone.star.project.query.j7.maintain.ReviewQuery;
import com.zeroone.star.project.vo.j7.maintain.ReviewVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：审车 服务实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Service
public class ReviewServiceImpl extends ServiceImpl<ReviewMapper, Review> implements IReviewService {

    /**
     * 未删除标记
     */
    private static final int NOT_DELETED = 0;

    /**
     * 已删除标记
     */
    private static final int DELETED = 1;

    @Resource
    UserHolder userHolder;

    @Override
    public PageDTO<ReviewVO> listReview(ReviewQuery query) {
        Page<ReviewVO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        baseMapper.selectReviewPage(page, query);
        return PageDTO.create(page);
    }

    @Override
    public Long addReview(ReviewAddDTO addDTO) {
        UserDTO currentUser = getCurrentUser();
        Review review = BeanUtil.copyProperties(addDTO, Review.class);
        review.setReviewId(null);
        review.setDeletedFlag(NOT_DELETED);
        review.setCreateUserId(Convert.toLong(currentUser.getId()));
        review.setCreateUserName(currentUser.getUsername());
        if (!save(review)) {
            throw new IllegalStateException("新增审车失败");
        }
        return review.getReviewId();
    }

    @Override
    public Long modifyReview(ReviewDTO reviewDTO) {
        UserDTO currentUser = getCurrentUser();
        Review exists = getById(reviewDTO.getReviewId());
        if (exists == null || !Integer.valueOf(NOT_DELETED).equals(exists.getDeletedFlag())) {
            throw new IllegalArgumentException("审车记录不存在或已删除");
        }
        Review review = BeanUtil.copyProperties(reviewDTO, Review.class);
        review.setUpdateUserId(Convert.toLong(currentUser.getId()));
        review.setUpdateUserName(currentUser.getUsername());
        if (!updateById(review)) {
            throw new IllegalStateException("修改审车失败");
        }
        return reviewDTO.getReviewId();
    }

    @Override
    public Long removeReview(Long reviewId) {
        UserDTO currentUser = getCurrentUser();
        // 逻辑删除：只置删除标记，不物理删除数据
        LambdaUpdateWrapper<Review> wrapper = new LambdaUpdateWrapper<>();
        wrapper.set(Review::getDeletedFlag, DELETED)
                .set(Review::getUpdateUserId, Convert.toLong(currentUser.getId()))
                .set(Review::getUpdateUserName, currentUser.getUsername())
                .set(Review::getUpdateTime, LocalDateTime.now())
                .eq(Review::getReviewId, reviewId)
                .eq(Review::getDeletedFlag, NOT_DELETED);
        if (!update(wrapper)) {
            throw new IllegalArgumentException("审车记录不存在或已删除");
        }
        return reviewId;
    }

    /**
     * 获取当前登录用户，取不到直接中止操作，避免写入空白的创建人信息
     * @return 当前登录用户
     */
    private UserDTO getCurrentUser() {
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser == null || currentUser.getId() == null) {
            throw new IllegalStateException("未获取到当前登录用户");
        }
        return currentUser;
    }
}
