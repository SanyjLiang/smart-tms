package com.zeroone.star.bizoffice.mapper.enterprise.invoice;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.bizoffice.entity.enterprise.invoice.OaInvoiceDO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.invoice.InvoiceQuery;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;

/**
 * <p>
 * 描述：发票查询、修改与逻辑删除数据访问接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
public interface InvoiceMapper extends BaseMapper<OaInvoiceDO> {

    /**
     * 条件分页查询发票信息
     * @param page mp分页对象
     * @param query 查询条件
     * @return 分页数据
     */
    Page<OaInvoiceDO> selectInvoicePage(Page<OaInvoiceDO> page, @Param("query") InvoiceQuery query);

    /**
     * 锁定本企业未删除的发票，避免修改与删除互相覆盖
     * @param invoiceId 发票ID
     * @param enterpriseId 当前企业ID
     * @return 发票实体，不存在时返回null
     */
    @Select("""
            SELECT invoice_id, invoice_heads, taxpayer_identification_number, account_number,
                   bank_name, remark, enterprise_id, disabled_flag, deleted_flag,
                   create_user_id, create_user_name, create_time, update_time
            FROM t_oa_invoice
            WHERE invoice_id = #{invoiceId} AND enterprise_id = #{enterpriseId} AND deleted_flag = 0
            FOR UPDATE
            """)
    OaInvoiceDO selectInvoiceForUpdate(@Param("invoiceId") Long invoiceId, @Param("enterpriseId") Long enterpriseId);

    /**
     * 修改发票业务字段，不修改所属企业及创建人信息，备注允许清空
     * @param invoice 发票实体，只写入允许修改的业务字段
     * @param enterpriseId 当前企业ID
     * @return 更新行数
     */
    @Update("""
            UPDATE t_oa_invoice
            SET invoice_heads = #{invoice.invoiceHeads}, taxpayer_identification_number = #{invoice.taxpayerIdentificationNumber},
                account_number = #{invoice.accountNumber}, bank_name = #{invoice.bankName}, remark = #{invoice.remark},
                disabled_flag = #{invoice.disabledFlag}, update_time = CURRENT_TIMESTAMP
            WHERE invoice_id = #{invoice.invoiceId} AND enterprise_id = #{enterpriseId} AND deleted_flag = 0
            """)
    int updateInvoice(@Param("invoice") OaInvoiceDO invoice, @Param("enterpriseId") Long enterpriseId);

    /**
     * 逻辑删除本企业发票，保留原始记录
     * @param invoiceId 发票ID
     * @param enterpriseId 当前企业ID
     * @return 更新行数
     */
    @Update("""
            UPDATE t_oa_invoice SET deleted_flag = 1, update_time = CURRENT_TIMESTAMP
            WHERE invoice_id = #{invoiceId} AND enterprise_id = #{enterpriseId} AND deleted_flag = 0
            """)
    int deleteInvoice(@Param("invoiceId") Long invoiceId, @Param("enterpriseId") Long enterpriseId);
}
