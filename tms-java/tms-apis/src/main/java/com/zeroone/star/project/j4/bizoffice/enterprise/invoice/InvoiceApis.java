package com.zeroone.star.project.j4.bizoffice.enterprise.invoice;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice.InvoiceAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice.InvoiceUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.invoice.InvoiceQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.invoice.InvoiceVO;
import jakarta.validation.constraints.Positive;

/**
 * <p>
 * 描述：发票信息接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
public interface InvoiceApis {

    /**
     * 条件分页查询发票信息
     * <p>按关键字（开票抬头/银行账户/创建人）与查询日期区间分页返回发票数据，日期格式 yyyy-MM-dd</p>
     * @param query 查询条件（含分页参数）
     * @return 发票分页数据
     */
    JsonVO<PageDTO<InvoiceVO>> queryInvoicePage(InvoiceQuery query);

    /**
     * 新建发票信息
     * <p>新建一条企业发票信息，返回操作结果</p>
     * @param dto 发票信息
     * @return 新建结果
     */
    JsonVO<String> addInvoice(InvoiceAddDTO dto);

    /**
     * 修改发票信息
     * <p>按发票ID修改发票信息，业务层需校验该发票是否属于当前企业</p>
     * @param dto 发票ID及修改信息
     * @return 修改结果
     */
    JsonVO<String> modifyInvoice(InvoiceUpdateDTO dto);

    /**
     * 删除发票信息
     * <p>按发票ID删除发票信息，业务层需校验该发票是否属于当前企业</p>
     * @param invoiceId 发票ID
     * @return 删除结果
     */
    JsonVO<String> removeInvoice(@Positive(message = "发票ID必须大于0") Long invoiceId);
}
