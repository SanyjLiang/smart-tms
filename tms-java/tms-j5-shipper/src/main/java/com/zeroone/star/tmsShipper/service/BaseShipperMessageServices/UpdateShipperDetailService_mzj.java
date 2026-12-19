package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices;

import com.zeroone.star.project.dto.j5.shipper.mzj.ShipperUpdateDTO;

public interface UpdateShipperDetailService_mzj {

    void updateShipperDetailMessage(Long shipperId, ShipperUpdateDTO dto);

}
