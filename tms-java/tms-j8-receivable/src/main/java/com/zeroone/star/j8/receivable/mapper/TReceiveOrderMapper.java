package com.zeroone.star.j8.receivable.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.receivable.entity.TReceiveOrder;
import com.zeroone.star.project.query.j8.receivable.ReceiveOrderQuery;
import com.zeroone.star.project.vo.j8.receivable.TotalVerificationVO;
import com.zeroone.star.project.vo.j8.receivable.VerificationVO;
import org.apache.ibatis.annotations.Param;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 收款单 Mapper 接口（提交核算归集 + 应收核销查询/统计）
 * </p>
 *
 * @author Featherwit022, wumeng
 * @since 2026-11-23
 */
public interface TReceiveOrderMapper extends BaseMapper<TReceiveOrder> {

    // ==================== 提交核算（Featherwit022）====================

    /**
     * 查同企业 + 同货主 + 同账期的「待对账且未删除」收款单，用于并入
     *
     * @param enterpriseId 企业ID
     * @param shipperId    货主ID
     * @param monthStart   账期起始（含）
     * @param monthEnd     账期截止（不含）
     * @return 可并入的收款单，没有则返回 null
     */
    TReceiveOrder selectPendingByGroup(@Param("enterpriseId") Long enterpriseId,
                                       @Param("shipperId") Long shipperId,
                                       @Param("monthStart") LocalDateTime monthStart,
                                       @Param("monthEnd") LocalDateTime monthEnd);

    /**
     * 按乐观锁把金额累加到收款单上，version 不匹配则更新 0 行。
     * 同时把 make_invoice_flag 只升不降地并入（GREATEST），并在原值为空时补写税点 / 备注 / 附件
     *
     * @param receiveOrderId  收款单ID
     * @param amount          本次追加金额
     * @param updateVersion   读取到的版本号
     * @param makeInvoiceFlag 本批是否需要开票（0 / 1）
     * @param taxPoint        税点，可为 null
     * @param remark          备注，可为 null
     * @param attachment      附件，可为 null
     * @return 实际更新行数
     */
    int addTotalAmount(@Param("receiveOrderId") Long receiveOrderId,
                       @Param("amount") BigDecimal amount,
                       @Param("updateVersion") Long updateVersion,
                       @Param("makeInvoiceFlag") Integer makeInvoiceFlag,
                       @Param("taxPoint") BigDecimal taxPoint,
                       @Param("remark") String remark,
                       @Param("attachment") String attachment);

    // ==================== 应收核销（wumeng）====================

    /**
     * 待核销列表：条件 + 分页，联表结果直接投影到 VO
     */
    IPage<VerificationVO> selectVerificationPage(Page<VerificationVO> page,
                                                 @Param("query") ReceiveOrderQuery query);

    /**
     * 金额统计：和列表同一套条件，不分页
     */
    TotalVerificationVO selectVerificationStat(@Param("query") ReceiveOrderQuery query);

    /**
     * 导出核销明细：与列表同一套筛选条件，不分页，返回导出 VO
     */
    java.util.List<com.zeroone.star.project.vo.j8.receivable.VerificationExportVO> selectVerificationExport(
            @Param("query") ReceiveOrderQuery query);
}
