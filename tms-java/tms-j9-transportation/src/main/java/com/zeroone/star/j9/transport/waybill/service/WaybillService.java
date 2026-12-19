package com.zeroone.star.j9.transport.waybill.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.waybill.*;
import com.zeroone.star.project.query.j9.waybill.WaybillPageQuery;
import com.zeroone.star.project.vo.j9.waybill.WaybillDetailVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillListVO;
import com.zeroone.star.project.query.j9.waybill.WaybillExportQuery;
import com.zeroone.star.project.vo.j9.waybill.FinishTransportVO;
import jakarta.servlet.http.HttpServletResponse;

public interface WaybillService {

    FinishTransportVO finishTransport(FinishTransportDTO dto);

    /**
     * 新增运单。
     *
     * @param dto 新增运单参数
     * @return 新运单ID
     */
    Long addWaybill(WaybillAddDTO dto);

    /**
     * 修改运单。
     *
     * @param dto 修改运单参数
     */
    void updateWaybill(WaybillUpdateDTO dto);

    /**
     * 修改运单审核状态。
     *
     * @param dto 运单ID与审核状态
     */
    void updateWaybillAuditStatus(WaybillAuditUpdateDTO dto);

    /**
     * 按条件查询当前企业的一页运单，并批量补齐当前页的关联展示资料。
     *
     * @param query 运单筛选条件及分页参数
     * @return 分页信息及运单列表项，空页返回空行列表
     */
    PageDTO<WaybillListVO> listWaybills(WaybillPageQuery query);

    /**
     * 按运单 ID 查询并组装基础信息、路线、货物、磅单及费用明细。
     *
     * @param waybillId 运单主键
     * @return 当前企业内的运单详情
     * @throws com.zeroone.star.project.exception.BusinessException 登录企业无效、运单不存在或无权访问
     */
    WaybillDetailVO getWaybillDetail(Long waybillId);

    /**
     * 作废运单（运单管理14）：锁行校验归属与状态，作废并重算订单分配。
     */
    void modifyCancelStatus(Long waybillId);

    /**
     * 修改运单箱号和铅封号。
     *
     * @param dto 运单ID、箱号、铅封号
     */
    void updateLeadSealAndContainerNumber(WaybillLeadSealContainerUpdateDTO dto);

    /**
     * 导出运单：按筛选条件查询运单及关联信息，生成 xlsx 写入响应。
     *
     * @param query    导出筛选条件
     * @param response 用于写回 xlsx 文件的响应对象
     */
    void exportWaybill(WaybillExportQuery query, HttpServletResponse response);

    /**
     * 根据选中的运单生成合同（运单管理10）：锁运单校验归属，防重复生成，
     * 运单号、订单号、签署人（按结算类型）、负责人（订单负责人）由运单带出。
     *
     * @param dto 运单ID及合同表单字段
     * @return 生成的合同ID
     */
    Long addWaybillContract(WaybillContractCreateDTO dto);
}
