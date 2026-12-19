package com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis;

import com.zeroone.star.project.dto.j5.shipper.ggk.AssignTransactionDTO;
import com.zeroone.star.project.vo.JsonVO;

import java.util.List;

public interface AssignTransactionApis {
    List<JsonVO<String>> assignTransaction(List<AssignTransactionDTO> assignTransactionDTOs);
}
