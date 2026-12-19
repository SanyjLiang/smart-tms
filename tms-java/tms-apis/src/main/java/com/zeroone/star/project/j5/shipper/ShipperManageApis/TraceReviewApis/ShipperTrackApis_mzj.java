package com.zeroone.star.project.j5.shipper.ShipperManageApis.TraceReviewApis;

import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.mzj.ShipperTrackVO;

public interface ShipperTrackApis_mzj {

    /**
     * 查看货主跟进记录详情
     * @param trackId 跟进记录id
     * @return 跟进记录详情
     */
    JsonVO<ShipperTrackVO> getTrackDetail(Long trackId);

}
