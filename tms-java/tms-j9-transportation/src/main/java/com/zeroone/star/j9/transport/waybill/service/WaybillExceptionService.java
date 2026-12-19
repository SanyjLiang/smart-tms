package com.zeroone.star.j9.transport.waybill.service;

import com.zeroone.star.project.dto.j9.waybill.WaybillExceptionAddDTO;
import com.zeroone.star.project.query.j9.waybill.WaybillExceptionQuery;
import com.zeroone.star.project.vo.j9.waybill.WaybillExceptionVO;
import java.util.List;

public interface WaybillExceptionService {
    List<WaybillExceptionVO> getExceptionListByWaybillId(WaybillExceptionQuery query);
    Long addWaybillException(WaybillExceptionAddDTO dto);
}
