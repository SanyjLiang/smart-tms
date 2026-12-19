package com.zeroone.star.project.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemAddDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemDTO;
import com.zeroone.star.project.query.j3.costitem.CostItemQuery;
import com.zeroone.star.project.vo.j3.costitem.CostItemVO;

import java.util.List;

/**
 * <p>
 * 费用项目业务服务。
 * </p>
 *
 * @author Sherry
 * @since 2026-11-24
 */
public interface ICostItemService {

    /**
     * 条件分页查询费用项目。
     *
     * @param query 查询条件
     * @return 费用项目分页数据
     */
    PageDTO<CostItemVO> queryCostItemList(CostItemQuery query);

    /**
     * 新增费用项目。
     *
     * @param dto 新增数据
     * @return 新增项目编号
     */
    Long addCostItem(CostItemAddDTO dto);

    /**
     * 修改费用项目。
     *
     * @param dto 修改数据
     * @return 修改后的项目编号
     */
    Long modifyCostItem(CostItemDTO dto);

    /**
     * 批量逻辑删除费用项目。
     *
     * @param ids 项目编号
     * @return 实际删除的项目编号
     */
    List<Long> removeCostItem(List<Long> ids);
}
