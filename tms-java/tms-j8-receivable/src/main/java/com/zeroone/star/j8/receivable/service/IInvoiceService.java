package com.zeroone.star.j8.receivable.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.j8.receivable.entity.ReceiveOrderInvoiceDO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceApplyDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceModifyDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceVoidDTO;
import com.zeroone.star.project.query.j8.receivable.InvoiceQuery;
import com.zeroone.star.project.vo.j8.receivable.InvoiceVO;

/**
 * <p>
 * 描述：开票业务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Java组
 * @version 1.0.0
 */
public interface IInvoiceService extends IService<ReceiveOrderInvoiceDO> {

    /**
     * 分页查询开票列表
     *
     * @param query 查询条件（收款单号、开票状态、开票时间范围、分页参数）
     * @return 分页结果
     */
    PageDTO<InvoiceVO> listInvoicePage(InvoiceQuery query);

    /**
     * 开票（支持批量）
     *
     * @param dto 开票入参
     */
    void applyInvoice(InvoiceApplyDTO dto);

    /**
     * 作废开票申请（支持批量）
     *
     * @param dto 作废入参
     */
    void voidInvoice(InvoiceVoidDTO dto);

    /**
     * 修改开票信息
     *
     * @param dto 修改入参
     */
    void modifyInvoice(InvoiceModifyDTO dto);
}
