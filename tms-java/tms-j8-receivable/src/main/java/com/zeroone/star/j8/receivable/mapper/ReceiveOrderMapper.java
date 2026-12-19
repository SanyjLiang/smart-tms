package com.zeroone.star.j8.receivable.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.receivable.entity.ReceiveOrder;
import com.zeroone.star.j8.receivable.entity.ReceiveOrderDO;
import com.zeroone.star.j8.receivable.entity.RocDateRange;
import com.zeroone.star.j8.receivable.entity.RocOperator;
import com.zeroone.star.j8.receivable.entity.RocOrderRow;
import com.zeroone.star.project.query.j8.receivable.RocQuery;
import com.zeroone.star.project.vo.j8.receivable.InvoiceVO;
import com.zeroone.star.project.vo.j8.receivable.RocOrderVO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.time.LocalDateTime;
import java.util.Collection;
import java.util.List;

/**
 * <p>
 * 收款单 Mapper（合并开票回写 + 应收核算查询）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Java组, PICO
 * @version 1.0.0
 */
@Mapper
public interface ReceiveOrderMapper extends BaseMapper<ReceiveOrderDO> {

    // ==================== 申请开票（huochixiaoluoshu）====================

    /**
     * 批量回写收款单开票状态
     *
     * @param ids           收款单ID集合
     * @param invoiceStatus 开票状态：1 未开票，2 已开票
     * @return 影响行数
     */
    int updateInvoiceStatusByIds(@Param("ids") Collection<Long> ids,
                                 @Param("invoiceStatus") Integer invoiceStatus);

    // ==================== 应收核算（PICO）====================

    List<RocOperator> findOperators(@Param("loginName") String loginName,
                                    @Param("enterpriseId") Long enterpriseId,
                                    @Param("tokenUserId") Long tokenUserId);

    boolean hasPermission(@Param("employeeId") long employeeId, @Param("enterpriseId") long enterpriseId,
                          @Param("permission") String permission);

    Page<RocOrderRow> selectRocPage(Page<RocOrderRow> page, @Param("enterpriseId") long enterpriseId,
                                   @Param("query") RocQuery query, @Param("dates") RocDateRange dates);

    RocOrderRow selectRocDetail(@Param("id") long id, @Param("enterpriseId") long enterpriseId);

    List<RocOrderVO.WaybillCharge> selectWaybillCharges(@Param("id") long id, @Param("enterpriseId") long enterpriseId);

    List<InvoiceVO> selectInvoices(@Param("id") long id, @Param("enterpriseId") long enterpriseId);

    List<RocOrderVO.MailAddress> selectMailAddresses(@Param("id") long id);

    List<RocOrderVO.VerificationRecord> selectVerificationRecords(@Param("id") long id);

    ReceiveOrder lockRoc(@Param("id") long id, @Param("enterpriseId") long enterpriseId);

    int confirmRoc(@Param("id") long id, @Param("operator") RocOperator operator,
                   @Param("pending") int pending, @Param("confirmed") int confirmed,
                   @Param("confirmTime") LocalDateTime confirmTime, @Param("attachment") String attachment);

    int voidRoc(@Param("id") long id, @Param("operator") RocOperator operator,
                @Param("pending") int pending, @Param("remark") String remark);

    int releaseWaybills(@Param("id") long id, @Param("enterpriseId") long enterpriseId);

    void deleteWaybillDetails(@Param("id") long id);

    void deleteInvoiceApplications(@Param("id") long id);

    Long findRemainingInvoice(@Param("id") long id);

    void deleteMailAddresses(@Param("id") long id);

    // ==================== 应收核算导出（sunbende 补）====================

    /**
     * 导出财务开票明细：只取已核算（check_status=2）且需开票（make_invoice_flag=1）的收款单下挂运单
     *
     * @param enterpriseId 当前企业ID
     * @param waybillId    运单ID，可选；传了则只导该运单
     * @return 开票明细
     */
    List<com.zeroone.star.project.vo.j8.receivable.RocAccountInvoiceVO> selectRocAccountInvoiceList(
            @Param("enterpriseId") long enterpriseId, @Param("waybillId") Long waybillId);

    /**
     * 导出对账明细：只取已核算（check_status=2）的收款单下挂运单
     *
     * @param enterpriseId 当前企业ID
     * @param waybillId    运单ID，可选；传了则只导该运单
     * @return 对账明细
     */
    List<com.zeroone.star.project.vo.j8.receivable.RocCheckDetailedVO> selectRocCheckDetailedList(
            @Param("enterpriseId") long enterpriseId, @Param("waybillId") Long waybillId);
}
