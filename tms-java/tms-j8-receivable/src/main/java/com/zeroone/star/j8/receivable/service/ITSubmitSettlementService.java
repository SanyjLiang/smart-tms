package com.zeroone.star.j8.receivable.service;

import com.zeroone.star.j8.receivable.excel.SubmitSettlementExcelRow;
import com.zeroone.star.project.dto.j8.receivable.SubmitAndInvoiceDTO;
import com.zeroone.star.project.dto.j8.receivable.SubmitSettlementDTO;
import com.zeroone.star.project.query.j8.receivable.SubmitSettlementQuery;

import java.util.List;

/**
 * <p>
 * 描述：提交核算 服务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featherwit022
 * @version 1.0.0
 */
public interface ITSubmitSettlementService {

    /**
     * 提交核算（无需开票）：校验运单、按企业+货主+账期归集收款单（make_invoice_flag=0）、
     * 回写运单提交标记与业务日期。不写开票信息与邮寄信息
     *
     * @param dto 运单ID集合 + 业务日期 + 收款单备注/附件
     */
    void submit(SubmitSettlementDTO dto);

    /**
     * 提交核算并开票：走同一条主流程，额外把收款单标为「需要开票」并登记待开票信息与邮寄信息。
     * 不执行实际开票，不写发票号/开票时间/开票人，也不把开票状态改成已开票
     *
     * @param dto 运单ID集合 + 业务日期 + 税点 + 受票方信息 + 邮寄信息
     */
    void submitAndInvoice(SubmitAndInvoiceDTO dto);

    /**
     * 按查询条件导出待提交核算运单，不分页
     *
     * @param query 查询条件
     * @return 导出数据行
     */
    List<SubmitSettlementExcelRow> listExportRows(SubmitSettlementQuery query);
}