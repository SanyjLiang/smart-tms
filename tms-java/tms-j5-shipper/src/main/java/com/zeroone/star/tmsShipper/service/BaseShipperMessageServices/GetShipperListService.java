package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j5.shipper.zzh.ShipperListQuery;
import com.zeroone.star.project.vo.j5.shipper.zzh.ShipperListVO;

public interface GetShipperListService {
    PageDTO<ShipperListVO> getShipperList(ShipperListQuery condition);
}
