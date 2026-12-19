package com.zeroone.star.j7.maintain.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j7.maintain.entity.Maintenance;
import com.zeroone.star.project.query.j7.maintain.MaintenanceQuery;
import com.zeroone.star.project.vo.j7.maintain.MaintenanceVO;
import org.apache.ibatis.annotations.Param;

/**
 * <p>
 * 描述：车辆保养Mapper接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 庸人の自扰
 * @version 1.0.0
 */
public interface MaintenanceMapper extends BaseMapper<Maintenance> {

    Page<MaintenanceVO> selectMaintenancePage(@Param("page") Page<MaintenanceVO> page,
                                              @Param("query") MaintenanceQuery query);
}
