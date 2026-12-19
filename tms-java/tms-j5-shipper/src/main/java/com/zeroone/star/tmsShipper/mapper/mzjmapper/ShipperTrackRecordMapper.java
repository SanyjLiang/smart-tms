package com.zeroone.star.tmsShipper.mapper.mzjmapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.tmsShipper.entity.mzj.TShipperTrack;
import org.apache.ibatis.annotations.Param;

public interface ShipperTrackRecordMapper extends BaseMapper<TShipperTrack> {

    String selectEmployeeName(@Param("employeeId") Long employeeId);

    String selectDepartmentName(@Param("employeeId") Long employeeId);
}
