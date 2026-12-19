package com.zeroone.star.project.j9.waybill;

import com.zeroone.star.project.dto.j9.waybill.ModifyRouteDTO;
import com.zeroone.star.project.dto.j9.waybill.UploadReceiptDTO;
import com.zeroone.star.project.query.j9.waybill.WaybillPathQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.waybill.ModifyRouteVO;
import com.zeroone.star.project.vo.j9.waybill.UploadReceiptVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillPathInfoVO;

public interface WaybillRouteApis {
    /**
     * 上传回单，关联公共文件服务返回的附件地址。
     * @param dto 运单ID与回单附件
     * @return 回单关联结果
     */
    JsonVO<UploadReceiptVO> uploadReceipt(UploadReceiptDTO dto);

    /**
     * 修改运单路线快照。
     * @param dto 运单ID、路线信息与地点列表
     * @return 修改后的路线
     */
    JsonVO<ModifyRouteVO> modifyRoute(ModifyRouteDTO dto);

    /**
     * 获取运单路线信息。
     * 用于修改运单路线表单回显，返回运单ID、运输距离和路线地点列表。
     *
     * @param query 查询条件，运单ID必填
     * @return 运单路线信息
     */
    JsonVO<WaybillPathInfoVO> getWaybillPathInfo(WaybillPathQuery query);

}
