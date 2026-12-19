package com.zeroone.star.project.j7.maintain;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.MaintenanceAddDTO;
import com.zeroone.star.project.dto.j7.maintain.MaintenanceDTO;
import com.zeroone.star.project.query.j7.maintain.MaintenanceQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.maintain.MaintenanceVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;

/**
 * <p>
 * 描述：汽车养护接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 庸人の自扰
 * @version 1.0.0
 */
@Tag(name = "车辆保养", description = "车辆保养相关接口")
public interface MaintenanceApis {
    /**
     * 分页条件查询保养列表，查询条件通过请求体传递
     * POST /maintenance/page/query
     * @param query 查询条件
     * @return 保养分页数据
     */
    @Operation(summary = "分页条件查询保养列表")
    JsonVO<PageDTO<MaintenanceVO>> queryMaintenanceList(MaintenanceQuery query);

    /**
     * 新增保养
     * POST /maintenance/add
     * @param addDTO 新增数据
     * @return 新增记录的主键
     */
    @Operation(summary = "新增保养")
    JsonVO<Long> addMaintenance(MaintenanceAddDTO addDTO);

    /**
     * 修改保养记录
     * POST /maintenance/update
     * @param maintenanceDTO 修改数据
     * @return 被修改记录的主键
     */
    @Operation(summary = "修改保养记录")
    JsonVO<Long> modifyMaintenance(MaintenanceDTO maintenanceDTO);

    /**
     * 删除保养（逻辑删除）
     * GET /maintenance/delete/{maintenanceId}
     * @param maintenanceId 保养记录编号
     * @return 被删除记录的主键
     */
    @Operation(summary = "删除保养")
    JsonVO<Long> removeMaintenance(Long maintenanceId);
}
