package com.zeroone.star.statistics.mapper;

import com.zeroone.star.project.query.j10.operation.VehicleWaybillStatisticsPageQuery;
import com.zeroone.star.statistics.entity.Waybill;
import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.List;
import java.util.Set;

/**
 * <p>
 * 运单 Mapper 接口
 * </p>
 *
 * @author xiaohan
 * @since 2026-11-25
 */
@Mapper
public interface WaybillMapper extends BaseMapper<Waybill> {

    /**
     * 查询车辆和司机id
     * @param vehicleIds
     * @return
     */
    List<Waybill> selectByVehicleIds(@Param("vehicleIds") Set<Long> vehicleIds,
                                     @Param("query")VehicleWaybillStatisticsPageQuery query);
}
