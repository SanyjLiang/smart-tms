package com.zeroone.star.bizoffice.service.enterprise.invoice;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.bizoffice.entity.enterprise.invoice.OaInvoiceDO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice.InvoiceAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice.InvoiceUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.invoice.InvoiceQuery;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.invoice.InvoiceVO;

/**
 * <p>
 * 描述：发票查询、新建、修改与删除服务
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
public interface IInvoiceService extends IService<OaInvoiceDO> {

    /**
     * 新建发票信息
     * @param dto 发票新增数据
     * @return 是否新建成功
     */
    boolean addInvoice(InvoiceAddDTO dto);

    /**
     * 获取发票列表（条件+分页）
     * @param query 查询条件
     * @return 分页发票数据
     */
    PageDTO<InvoiceVO> listInvoicePage(InvoiceQuery query);

    /**
     * 修改本企业未删除的发票
     * @param dto 发票修改信息
     */
    void updateInvoice(InvoiceUpdateDTO dto);

    /**
     * 逻辑删除本企业发票
     * @param invoiceId 发票ID
     */
    void removeInvoice(Long invoiceId);
}
