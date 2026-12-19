package com.zeroone.star.project.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.entity.CostItemDO;
import com.zeroone.star.project.query.j3.costitem.CostItemQuery;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.time.LocalDateTime;
import java.util.Collection;
import java.util.List;

/**
 * <p>
 * 费用项目 Mapper。
 * </p>
 *
 * @author Sherry
 * @since 2026-11-24
 */
@Mapper
public interface CostItemMapper extends BaseMapper<CostItemDO> {

    /**
     * 分页查询未删除的费用项目。
     *
     * @param page  分页参数
     * @param query 查询条件
     * @return 费用项目分页数据
     */
    Page<CostItemDO> selectCostItemPage(
            Page<CostItemDO> page, @Param("query") CostItemQuery query);

    /**
     * 修改前锁定费用项目，避免并发修改相互覆盖。
     *
     * @param costItemId 费用项目编号
     * @return 未删除的费用项目
     */
    CostItemDO selectActiveByIdForUpdate(@Param("costItemId") Long costItemId);

    /**
     * 统计同类型、同分类下的同名项目数量。
     *
     * @param name      项目名称
     * @param type      费用类型
     * @param category  费用分类
     * @param excludeId 修改时需要排除的项目编号
     * @return 重名数量
     */
    int countDuplicate(
            @Param("name") String name,
            @Param("type") Integer type,
            @Param("category") Integer category,
            @Param("excludeId") Long excludeId);

    /**
     * 查询给定编号中仍存在且未删除的项目。
     *
     * @param ids 项目编号
     * @return 可删除的项目编号
     */
    List<Long> selectExistingIds(@Param("ids") Collection<Long> ids);

    /**
     * 批量逻辑删除费用项目。
     *
     * @param ids        项目编号
     * @param updateTime 更新时间
     * @return 实际删除条数
     */
    int logicalDeleteByIds(
            @Param("ids") Collection<Long> ids,
            @Param("updateTime") LocalDateTime updateTime);

    /**
     * 更新费用项目的可编辑字段。
     *
     * @param item 待更新数据
     * @return 实际更新条数
     */
    int updateCostItem(@Param("item") CostItemDO item);
}
