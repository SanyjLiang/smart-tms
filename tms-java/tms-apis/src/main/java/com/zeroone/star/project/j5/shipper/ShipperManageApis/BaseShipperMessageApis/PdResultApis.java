package com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis;

import com.zeroone.star.project.dto.j5.shipper.ggk.pdresultDTO;
import com.zeroone.star.project.vo.JsonVO;

import java.util.List;

public interface PdResultApis {
    List<JsonVO<String>> pdresultapis(List<pdresultDTO>pdresultDTOS);
}
