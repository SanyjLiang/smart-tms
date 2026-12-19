package com.zeroone.star.project.j5.shipper.ShipperManageApis.EmailAdressApis;

import com.zeroone.star.project.vo.JsonVO;

public interface deleteEmailAddressApi {
    JsonVO<String> deleteEmailAddress(Integer shipperEmailId);
}
