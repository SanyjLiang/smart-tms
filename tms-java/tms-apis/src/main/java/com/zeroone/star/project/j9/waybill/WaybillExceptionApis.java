package com.zeroone.star.project.j9.waybill;

import com.zeroone.star.project.dto.j9.waybill.WaybillExceptionAddDTO;
import com.zeroone.star.project.query.j9.waybill.WaybillExceptionQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillExceptionVO;

import java.util.List;

public interface WaybillExceptionApis {
    /**
     * 根据运单ID获取异常列表。
     * @param query 对象
     * @return 当前运单的异常记录列表
     */
    JsonVO<List<WaybillExceptionVO>> getExceptionListByWaybillId(WaybillExceptionQuery query);
    /**
     * 新增运单异常。
     * @param dto 新增异常数据
     * @return 新增成功后的异常ID
     */
    JsonVO<Long> addWaybillException(WaybillExceptionAddDTO dto);

}
