package com.zeroone.star.project.j5.shipper.ShipperManageApis.EmailAdressApis;

import com.zeroone.star.project.dto.j5.shipper.UpdateShipperEmailDTO;
import com.zeroone.star.project.vo.JsonVO;

public interface updateEmailAddressApi {
    JsonVO<String> updateEmailAddress(UpdateShipperEmailDTO updateShipperEmailDTO);
}
