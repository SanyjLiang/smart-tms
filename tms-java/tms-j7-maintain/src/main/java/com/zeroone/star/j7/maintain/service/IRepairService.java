package com.zeroone.star.j7.maintain.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.j7.maintain.entity.Repair;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.RepairAddDTO;
import com.zeroone.star.project.dto.j7.maintain.RepairDTO;
import com.zeroone.star.project.query.j7.maintain.RepairQuery;
import com.zeroone.star.project.vo.j7.maintain.RepairVO;

/**
 * <p>
 * 描述：维修 服务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
public interface IRepairService extends IService<Repair> {

    /**
     * 分页条件查询维修列表
     * @param query 查询条件
     * @return 维修分页数据
     */
    PageDTO<RepairVO> listRepair(RepairQuery query);

    /**
     * 新增维修（主表 + 维修内容）
     * @param addDTO 新增数据
     * @return 新增记录的主键
     */
    Long addRepair(RepairAddDTO addDTO);

    /**
     * 修改维修（主表 + 全量替换维修内容）
     * @param repairDTO 修改数据
     * @return 被修改记录的主键
     */
    Long modifyRepair(RepairDTO repairDTO);

    /**
     * 删除维修（逻辑删除）
     * @param repairId 维修记录编号
     * @return 被删除记录的主键
     */
    Long removeRepair(Long repairId);
}
