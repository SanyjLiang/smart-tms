package com.zeroone.star.j7.maintain.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j7.maintain.entity.Repair;
import com.zeroone.star.project.query.j7.maintain.RepairQuery;
import com.zeroone.star.project.vo.j7.maintain.RepairVO;
import org.apache.ibatis.annotations.Param;

/**
 * <p>
 * 描述：维修 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
public interface RepairMapper extends BaseMapper<Repair> {

    /**
     * 分页查询维修列表，同时带出维修对象名称和维修厂家名称
     * @param page  分页参数
     * @param query 查询条件
     * @return 维修分页数据
     */
    Page<RepairVO> selectRepairPage(@Param("page") Page<RepairVO> page, @Param("query") RepairQuery query);

    /**
     * 查询车辆所属企业ID，同时校验车辆存在且未删除
     * @param vehicleId 车辆ID
     * @return 企业ID，车辆不存在或已删除时返回 null
     */
    Long selectVehicleEnterpriseId(@Param("vehicleId") Long vehicleId);

    /**
     * 查询挂车所属企业ID，同时校验挂车存在且未删除
     * @param bracketId 挂车ID
     * @return 企业ID，挂车不存在或已删除时返回 null
     */
    Long selectBracketEnterpriseId(@Param("bracketId") Long bracketId);

    /**
     * 统计未删除的维修厂家数量，用于校验厂家是否存在
     * @param repairPlantId 维修厂家ID
     * @return 未删除的厂家数量
     */
    int countActiveRepairPlant(@Param("repairPlantId") Long repairPlantId);
}
