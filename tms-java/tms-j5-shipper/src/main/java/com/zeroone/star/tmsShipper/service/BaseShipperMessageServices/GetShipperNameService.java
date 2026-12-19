package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices;

import com.zeroone.star.project.query.j5.shipper.zzh.ShipperNameQuery;
import com.zeroone.star.project.vo.j5.shipper.zzh.ShipperNameVO;

import java.util.List;

public interface GetShipperNameService {
    List<ShipperNameVO> getShipperName(ShipperNameQuery condition);
}
