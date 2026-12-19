package com.zeroone.star.project.j9.waybill;

import com.zeroone.star.project.dto.j9.waybill.*;
import com.zeroone.star.project.query.j9.waybill.WaybillExportQuery;
import com.zeroone.star.project.query.j9.waybill.WaybillPageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.waybill.FinishTransportVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillDetailVO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.j9.waybill.WaybillListVO;
import jakarta.servlet.http.HttpServletResponse;


/**
 * 运单管理接口定义。
 */
public interface WaybillApis {



    /**
     * 完成运输。
     * @param dto 运单ID
     * @return 运单完成状态与完成时间
     */
    JsonVO<FinishTransportVO> finishTransport(FinishTransportDTO dto);


    /**
     * 新增运单。
     * 接收订单分配数据，生成运单。
     *
     * @param dto 新增运单参数
     * @return 操作结果提示
     */
    JsonVO<String> addWaybill(WaybillAddDTO dto);

    /**
     * 修改运单。
     * 修改运单的结算方式、结算类型、运输方式、司机车辆和业务时间等信息。
     *
     * @param dto 修改运单参数
     * @return 操作结果提示
     */
    JsonVO<String> updateWaybill( WaybillUpdateDTO dto);

    /**
     * 导出运单。
     * @param query    导出查询条件
     * @param response 用于写回 xlsx 文件的响应对象
     */
    void exportWaybill(WaybillExportQuery query, HttpServletResponse response);




    /**
     * 获取运单列表（分页及条件查询）
     * @param query
     * @return
     * */
    JsonVO<PageDTO<WaybillListVO>> queryWaybillPage( WaybillPageQuery query);

    /**
     * 根据运单ID获取运单详情，费用明细随详情一并返回
     * @param waybillId
     * @return
     * */
    JsonVO<WaybillDetailVO> queryWaybillDetail(Long waybillId);





    /**
     * 作废运单。
     *
     * @param waybillId 运单ID
     * @return 操作结果提示
     */
    JsonVO<String> modifyCancelStatus(Long waybillId);



    /**
     * 修改运单审核状态。
     * @param dto 运单ID与审核状态
     * @return 操作结果提示
     */
    JsonVO<String> updateWaybillAuditStatus(WaybillAuditUpdateDTO dto);

    /**
     * 修改运单箱号和铅封号。
     * @param dto 运单ID、箱号、铅封号
     * @return 操作结果提示
     */
    JsonVO<String> updateLeadSealAndContainerNumber(WaybillLeadSealContainerUpdateDTO dto);

    /**
     * 根据选中的运单生成合同。
     *
     * @param dto 运单ID及合同表单字段
     * @return 生成的合同ID
     */
    JsonVO<Long> addWaybillContract(WaybillContractCreateDTO dto);

}
