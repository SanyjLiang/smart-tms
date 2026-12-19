package com.zeroone.star.j8.receivable.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.receivable.RocConfirmDto;
import com.zeroone.star.project.dto.j8.receivable.RocInvalidDto;
import com.zeroone.star.project.query.j8.receivable.RocExportQuery;
import com.zeroone.star.project.query.j8.receivable.RocQuery;
import com.zeroone.star.project.vo.j8.receivable.RocOrderVO;
import com.zeroone.star.project.vo.j8.receivable.RocShowVO;
import jakarta.servlet.http.HttpServletResponse;

public interface IRocService {
    PageDTO<RocShowVO> queryPage(RocQuery query);

    RocOrderVO getDetail(Long receiveOrderId);

    long confirm(RocConfirmDto dto);

    long voidOrder(RocInvalidDto dto);

    /**
     * 导出收款单明细（条件与列表一致，不分页）
     *
     * @param query    查询条件
     * @param response 响应（写出 Excel）
     */
    void exportOrders(RocQuery query, HttpServletResponse response);

    /**
     * 导出财务开票明细：只导已核算且需开票的运单
     *
     * @param query    查询条件
     * @param response 响应（写出 Excel）
     */
    void exportAccountInvoices(RocExportQuery query, HttpServletResponse response);

    /**
     * 导出对账明细：只导已核算的运单
     *
     * @param query    查询条件
     * @param response 响应（写出 Excel）
     */
    void exportCheckDetails(RocExportQuery query, HttpServletResponse response);
}
