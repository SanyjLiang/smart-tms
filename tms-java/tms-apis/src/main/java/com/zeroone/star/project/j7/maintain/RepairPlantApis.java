package com.zeroone.star.project.j7.maintain;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.QueryRepairPlantDTO;
import com.zeroone.star.project.dto.j7.maintain.repairPlantDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.maintain.repairPlantVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;

/**
 * <p>
 * 描述：维修地点接口定义（对应版本计划脑图"维保管理-维修地点"4个接口）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Tag(name = "维修地点", description = "维修地点相关接口：列表分页查询、新增、修改、删除")
public interface RepairPlantApis {

    /**
     * 分页条件查询维修地点列表
     * POST /repair-plant/page/query
     * 注意：维修地详细通过维修管理分页查询接口获取数据
     * @param query 查询条件
     * @return 维修地点分页数据
     */
    @Operation(summary = "获取维修地点列表（条件、分页）")
    JsonVO<PageDTO<repairPlantVO>> queryRepairPlantList(QueryRepairPlantDTO query);

    /**
     * 新增维修地点
     * POST /repair-plant/add
     * @param repairPlantDTO 维修地点数据
     * @return 新增记录的主键
     */
    @Operation(summary = "新增维修地点")
    JsonVO<Long> addRepairPlant(repairPlantDTO repairPlantDTO);

    /**
     * 修改维修地点
     * POST /repair-plant/modify
     * @param repairPlantDTO 维修地点数据
     * @return 被修改记录的主键
     */
    @Operation(summary = "修改维修地点")
    JsonVO<Long> modifyRepairPlant(repairPlantDTO repairPlantDTO);

    /**
     * 删除维修地点
     * GET /repair-plant/delete/{id}
     * @param id 维修地点id
     * @return 被删除记录的主键
     */
    @Operation(summary = "删除维修地点")
    JsonVO<Long> deleteRepairPlant(@Parameter(description = "维修地点id") Long id);
}
