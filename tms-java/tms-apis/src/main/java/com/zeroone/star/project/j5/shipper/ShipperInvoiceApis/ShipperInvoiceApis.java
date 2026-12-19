package com.zeroone.star.project.j5.shipper.ShipperInvoiceApis;

import com.zeroone.star.project.dto.j5.shipper.InvoiceDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.InvoiceVO;

import java.util.List;

/**
 * @author 严家星
 * @version 1.0.0
 * @date 2026/11/21
 */
public interface ShipperInvoiceApis {
    /**
     * 获取开票列表
     *
     * @return 开票信息列表
     */
    JsonVO<List<InvoiceVO>> getInvoiceList();

    /**
     * 新增开票信息
     *
     * @param invoiceDTO 开票信息
     * @return 新增成功的开票信息ID
     */
    JsonVO<Long> insertInvoice(InvoiceDTO invoiceDTO);
}