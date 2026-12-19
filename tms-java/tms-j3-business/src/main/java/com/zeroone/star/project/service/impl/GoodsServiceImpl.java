package com.zeroone.star.project.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.goods.GoodsAddDTO;
import com.zeroone.star.project.dto.j3.goods.GoodsDTO;
import com.zeroone.star.project.entity.GoodsDO;
import com.zeroone.star.project.mapper.GoodsMapper;
import com.zeroone.star.project.query.j3.goods.GoodsQuery;
import com.zeroone.star.project.service.IGoodsService;
import com.zeroone.star.project.util.BusinessMaterialHelper;
import com.zeroone.star.project.vo.j3.goods.GoodsVO;
import jakarta.annotation.Resource;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Objects;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：货物管理 服务实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @since 2026-11-25
 */
@Service
public class GoodsServiceImpl extends ServiceImpl<GoodsMapper, GoodsDO> implements IGoodsService {

    @Autowired(required = false)
    private UserHolder userHolder;

    @Resource
    private MsGoodsMapper msGoodsMapper;

    @Override
    public PageDTO<GoodsVO> queryGoodsList(GoodsQuery query) {
        BusinessMaterialHelper.validateDateRange(query.getCreateTimeBegin(), query.getCreateTimeEnd());

        // 1. 构建分页对象：当前页、每页条数
        Page<GoodsDO> page = new Page<>(query.getPageIndex(), query.getPageSize());

        // 2. 构建查询条件
        LambdaQueryWrapper<GoodsDO> wrapper = new LambdaQueryWrapper<>();

        // 2.1 企业隔离：只查询当前登录用户所属企业的数据
        UserDTO user = BusinessMaterialHelper.getCurrentUserSafely(userHolder);
        if (user != null && user.getEnterpriseId() != null) {
            wrapper.eq(GoodsDO::getEnterpriseId, user.getEnterpriseId());
        }

        // 2.2 关键字模糊查询：货物名称 / 编号(goods_id) / 创建人
        String keyword = query.getKeyword() == null ? null : query.getKeyword().trim();
        wrapper.and(StringUtils.hasText(keyword), w -> w
                .like(GoodsDO::getGoodsName, keyword)
                .or().like(GoodsDO::getGoodsId, keyword)
                .or().like(GoodsDO::getCreateUserName, keyword));

        // 2.3 创建时间范围：起始日含当天 00:00:00，结束日含当天 23:59:59.999...
        if (query.getCreateTimeBegin() != null) {
            wrapper.ge(GoodsDO::getCreateTime, query.getCreateTimeBegin().atStartOfDay());
        }
        if (query.getCreateTimeEnd() != null) {
            wrapper.lt(GoodsDO::getCreateTime, query.getCreateTimeEnd().plusDays(1).atStartOfDay());
        }

        // 2.4 排序：sort 越小越靠前，同 sort 按货物编号升序
        wrapper.orderByAsc(GoodsDO::getSort).orderByAsc(GoodsDO::getGoodsId);

        // 3. 执行分页查询（@TableLogic 会自动附加 deleted_flag = 0）
        Page<GoodsDO> result = baseMapper.selectPage(page, wrapper);

        // 4. 把 DO 分页结果转成 VO 分页结果返回
        return BusinessMaterialHelper.ensureRowsNotNull(PageDTO.create(result, GoodsVO::new));
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addGoods(GoodsAddDTO dto) {
        // 从登录上下文获取当前用户
        UserDTO user = BusinessMaterialHelper.getCurrentUserSafely(userHolder);
        if (user == null || user.getEnterpriseId() == null) {
            return null;
        }

        String name = dto.getGoodsName().trim();
        String type = dto.getGoodsType().trim();
        if (countDuplicate(name, type, user.getEnterpriseId(), null) > 0) {
            throw new IllegalArgumentException("同企业下相同名称与类型的货物已存在：" + name);
        }

        // MapStruct 转换
        GoodsDO entity = msGoodsMapper.goodsAddDtoToGoods(dto);
        LocalDateTime now = LocalDateTime.now();
        entity.setGoodsName(name)
                .setGoodsType(type)
                .setSort(dto.getSort() == null ? 0 : dto.getSort())
                .setDeletedFlag(0)
                .setEnterpriseId(user.getEnterpriseId())
                .setCreateUserId(BusinessMaterialHelper.resolveUserId(user))
                .setCreateUserName(BusinessMaterialHelper.resolveUserName(user))
                .setCreateTime(now)
                .setUpdateTime(now);

        if (!save(entity)) {
            return null;
        }
        return entity.getGoodsId();
    }

    /**
     * 修改货物
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long modifyGoods(GoodsDTO dto) {
        // 1. 校验货物是否存在（@TableLogic 会自动过滤已删除数据）
        GoodsDO old = getById(dto.getGoodsId());
        if (old == null) {
            throw new IllegalArgumentException("货物不存在或已删除：" + dto.getGoodsId());
        }

        // 企业隔离校验：若存在当前登录用户企业信息，不允许跨企业修改
        UserDTO user = BusinessMaterialHelper.getCurrentUserSafely(userHolder);
        if (user != null && user.getEnterpriseId() != null
                && old.getEnterpriseId() != null
                && !Objects.equals(user.getEnterpriseId(), old.getEnterpriseId())) {
            throw new IllegalArgumentException("无权修改其他企业的货物");
        }

        String name = dto.getGoodsName().trim();
        String type = dto.getGoodsType().trim();
        if (countDuplicate(name, type, old.getEnterpriseId(), dto.getGoodsId()) > 0) {
            throw new IllegalArgumentException("同企业下相同名称与类型的货物已存在：" + name);
        }

        // 2. 更新货物信息
        boolean updated = lambdaUpdate()
                .eq(GoodsDO::getGoodsId, dto.getGoodsId())
                .set(GoodsDO::getGoodsName, name)
                .set(GoodsDO::getGoodsType, type)
                .set(GoodsDO::getSort, dto.getSort() == null ? 0 : dto.getSort())
                .set(GoodsDO::getUpdateTime, LocalDateTime.now())
                .update();
        if (!updated) {
            throw new IllegalStateException("修改货物失败：" + dto.getGoodsId());
        }

        return dto.getGoodsId();
    }

    /**
     * 批量删除货物（逻辑删除）
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public List<Long> removeGoods(List<Long> ids) {
        // 1. 校验ID列表不能为空
        if (ids == null || ids.isEmpty()) {
            throw new IllegalArgumentException("请选择要删除的货物");
        }

        // 2. 校验每个ID是否合法
        for (Long id : ids) {
            if (id == null || id <= 0) {
                throw new IllegalArgumentException("货物ID不合法");
            }
        }

        // 3. 对ID列表去重
        List<Long> uniqueIds = new ArrayList<>(new LinkedHashSet<>(ids));

        // 4. 查询真实存在且未删除的记录
        List<GoodsDO> existEntities = listByIds(uniqueIds);
        if (existEntities.size() != uniqueIds.size()) {
            throw new IllegalStateException("部分货物不存在或已被删除，批量删除失败");
        }

        // 企业隔离校验：若存在当前登录用户企业信息，不允许跨企业删除
        UserDTO user = BusinessMaterialHelper.getCurrentUserSafely(userHolder);
        if (user != null && user.getEnterpriseId() != null) {
            boolean crossTenant = existEntities.stream()
                    .anyMatch(item -> item.getEnterpriseId() != null
                            && !Objects.equals(user.getEnterpriseId(), item.getEnterpriseId()));
            if (crossTenant) {
                throw new IllegalArgumentException("无权删除其他企业的货物");
            }
        }

        List<Long> existIds = existEntities.stream()
                .map(GoodsDO::getGoodsId)
                .collect(Collectors.toList());

        // 5. 执行批量逻辑删除（@TableLogic 会自动把 deleted_flag 置为 1）
        boolean removed = removeByIds(existIds);
        if (!removed) {
            throw new IllegalStateException("删除货物失败");
        }

        // 6. 返回删除成功的编号
        return existIds;
    }

    private long countDuplicate(String goodsName, String goodsType, Long enterpriseId, Long excludeId) {
        LambdaQueryWrapper<GoodsDO> wrapper = new LambdaQueryWrapper<GoodsDO>()
                .eq(GoodsDO::getGoodsName, goodsName)
                .eq(GoodsDO::getGoodsType, goodsType)
                .eq(enterpriseId != null, GoodsDO::getEnterpriseId, enterpriseId)
                .isNull(enterpriseId == null, GoodsDO::getEnterpriseId)
                .ne(excludeId != null, GoodsDO::getGoodsId, excludeId);
        return baseMapper.selectCount(wrapper);
    }
}
