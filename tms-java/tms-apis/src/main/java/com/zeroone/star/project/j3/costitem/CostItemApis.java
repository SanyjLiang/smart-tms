package com.zeroone.star.project.j3.costitem;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemAddDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemDTO;
import com.zeroone.star.project.query.j3.costitem.CostItemQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.costitem.CostItemVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;

import java.util.List;

/**
 * <p>
 * 描述：费用项目接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Sherry
 * @since 2026-11-20
 */
@Tag(name = "费用项目", description = "费用项目条件分页查询及增删改操作")
public interface CostItemApis {

    /**
     * 获取费用项目列表（条件+分页）。
     *
     * @param query 查询条件
     * @return 费用项目分页数据
     */
    @Operation(summary = "获取费用项目列表（条件+分页）",
            description = "支持按项目名称、类型和分类筛选，默认查询第 1 页、每页 10 条")
    JsonVO<PageDTO<CostItemVO>> queryCostItemList(@Valid CostItemQuery query);

    /**
     * 新增费用项目。
     *
     * @param dto 新增数据
     * @return 新增费用项目编号
     */
    @Operation(summary = "新增费用项目", description = "同一类型和分类下项目名称不能重复")
    JsonVO<Long> addCostItem(@Valid CostItemAddDTO dto);

    /**
     * 修改费用项目。
     *
     * @param dto 修改数据
     * @return 修改费用项目编号
     */
    @Operation(summary = "修改费用项目", description = "根据费用项目编号更新名称、类型、分类、排序和备注")
    JsonVO<Long> modifyCostItem(@Valid CostItemDTO dto);

    /**
     * 删除费用项目。
     *
     * @param ids 要删除的费用项目编号
     * @return 已删除的费用项目编号
     */
    @Operation(summary = "删除费用项目", description = "支持批量逻辑删除")
    JsonVO<List<Long>> removeCostItem(
            @NotEmpty @Size(max = 100, message = "单次最多删除100个费用项目")
            List<@Positive Long> ids);
}
