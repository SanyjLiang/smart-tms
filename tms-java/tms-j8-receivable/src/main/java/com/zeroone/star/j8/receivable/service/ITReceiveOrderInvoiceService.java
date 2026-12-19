package com.zeroone.star.j8.receivable.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderInvoice;
import com.zeroone.star.project.dto.j8.receivable.InvoiceModifyDTO;

/**
 * <p>
 * 收款单-开票信息 服务类
 * </p>
 *
 * @author wumeng
 * @since 2026-11-25
 */
public interface ITReceiveOrderInvoiceService extends IService<TReceiveOrderInvoice> {

    /**
     * 修改开票信息
     */
    void modify(InvoiceModifyDTO dto);
}
