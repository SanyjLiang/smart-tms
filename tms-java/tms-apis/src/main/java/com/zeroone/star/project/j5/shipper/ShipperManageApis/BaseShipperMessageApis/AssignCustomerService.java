package com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis;

import com.zeroone.star.project.dto.j5.shipper.aoyu.AssignCustomerDTO;
import com.zeroone.star.project.vo.JsonVO;

public interface AssignCustomerService {
    /** 批量分配客服负责人 */
    JsonVO<Long> assignCustomerService(AssignCustomerDTO dto);
}
