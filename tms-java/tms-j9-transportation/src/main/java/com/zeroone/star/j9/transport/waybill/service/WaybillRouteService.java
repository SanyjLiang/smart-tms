package com.zeroone.star.j9.transport.waybill.service;

import com.zeroone.star.project.dto.j9.waybill.ModifyRouteDTO;
import com.zeroone.star.project.dto.j9.waybill.UploadReceiptDTO;
import com.zeroone.star.project.query.j9.waybill.WaybillPathQuery;
import com.zeroone.star.project.vo.j9.waybill.ModifyRouteVO;
import com.zeroone.star.project.vo.j9.waybill.UploadReceiptVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillPathInfoVO;

public interface WaybillRouteService {
    UploadReceiptVO uploadReceipt(UploadReceiptDTO dto);

    ModifyRouteVO modifyRoute(ModifyRouteDTO dto);

    WaybillPathInfoVO getWaybillPathInfo(WaybillPathQuery query);
}
