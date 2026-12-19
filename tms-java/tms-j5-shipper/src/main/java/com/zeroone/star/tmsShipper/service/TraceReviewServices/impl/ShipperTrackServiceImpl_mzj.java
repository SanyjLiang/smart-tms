package com.zeroone.star.tmsShipper.service.TraceReviewServices.impl;

import com.zeroone.star.project.vo.j5.shipper.mzj.ShipperTrackVO;
import com.zeroone.star.tmsShipper.entity.mzj.TShipperTrack;
import com.zeroone.star.tmsShipper.mapper.mzjmapper.ShipperTrackRecordMapper;
import com.zeroone.star.tmsShipper.service.TraceReviewServices.ShipperTrackConvertMapper_mzj;
import com.zeroone.star.tmsShipper.service.TraceReviewServices.ShipperTrackService_mzj;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * <p>
 * 描述：获取货主跟进记录
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Service
@Transactional(rollbackFor = Exception.class)
public class ShipperTrackServiceImpl_mzj implements ShipperTrackService_mzj {

    @Resource
    ShipperTrackRecordMapper trackRecordMapper;

    @Resource
    ShipperTrackConvertMapper_mzj trackConvertMapper;

    @Override
    public ShipperTrackVO getShipperTrackMessage(Long trackId) {

        if(trackId == null){
            throw new IllegalArgumentException("跟进记录id不能为空");
        }

        TShipperTrack track = trackRecordMapper.selectById(trackId);
        if(track == null){
            throw new IllegalArgumentException("跟进记录不存在, trackId=" + trackId);
        }
        ShipperTrackVO vo = trackConvertMapper.trackToVO(track);

        Long employeeId = track.getEmployeeId();
        if(employeeId != null){
            String employeeName = trackRecordMapper.selectEmployeeName(employeeId);
            String departmentName = trackRecordMapper.selectDepartmentName(employeeId);
            vo.setEmployeeName(employeeName);
            vo.setDepartmentName(departmentName);
        }

        return vo;
    }
}
