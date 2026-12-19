package com.zeroone.star.project.j7.maintain;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.RepairAddDTO;
import com.zeroone.star.project.dto.j7.maintain.RepairDTO;
import com.zeroone.star.project.query.j7.maintain.RepairQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.maintain.RepairVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;

/**
 * <p>
 * 描述：维修管理接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@Tag(name = "维修管理", description = "车辆维修记录相关接口")
public interface RepairApis {

    /**
     * 分页条件查询维修列表，查询条件通过请求体传递
     * POST /repair/page/query
     * @param query 查询条件
     * @return 维修分页数据
     */
    @Operation(summary = "分页条件查询维修列表")
    JsonVO<PageDTO<RepairVO>> queryRepairList(RepairQuery query);

    /**
     * 新增维修
     * POST /repair/add
     * @param addDTO 新增数据
     * @return 新增记录的主键
     */
    @Operation(summary = "新增维修")
    JsonVO<Long> addRepair(RepairAddDTO addDTO);

    /**
     * 修改维修
     * POST /repair/update
     * @param repairDTO 修改数据
     * @return 被修改记录的主键
     */
    @Operation(summary = "修改维修")
    JsonVO<Long> modifyRepair(RepairDTO repairDTO);

    /**
     * 删除维修（逻辑删除）
     * GET /repair/delete/{repairId}
     * @param repairId 维修记录编号
     * @return 被删除记录的主键
     */
    @Operation(summary = "删除维修")
    JsonVO<Long> removeRepair(Long repairId);
}
