package com.zeroone.star.project.j5.shipper.ShipperManageApis.TraceReviewApis;


import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactAddDTO;
import com.zeroone.star.project.dto.j5.shipper.clrdja.FollowAddDTO;
import com.zeroone.star.project.vo.JsonVO;

import java.util.List;

public interface FollowAddApis_clrdja {

    /**
     * 新增跟进记录
     */
    JsonVO<Long> addFollow(FollowAddDTO dto);
}
