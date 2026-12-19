package com.zeroone.star.j8.transitcost.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostAuditApproveDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostAuditDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostRelateWaybillDTO;
import com.zeroone.star.project.query.j8.transitcost.CostAuditQuery;
import com.zeroone.star.project.vo.j8.transitcost.CostAuditVO;

/**
 * <p>
 * 费用审核 业务接口
 * </p>
 * 负责费用单据的新增、修改、删除，六类单据（moduleType 1~6）共用
 *
 * @author changmeng
 * @since 2026-11-24
 */
public interface CostAuditService {

    /**
     * 条件 + 分页查询费用审核列表（企业隔离）
     *
     * @param query 查询条件
     * @return 分页数据
     */
    PageDTO<CostAuditVO> queryPage(CostAuditQuery query);

    /**
     * 新增费用：先写明细表，再写汇总表
     *
     * @param dto 费用单据
     * @return 新增的汇总表ID
     */
    Long add(CostAuditDTO dto);

    /**
     * 修改费用：仅待审核状态可修改
     *
     * @param dto 费用单据，tabulationId 必传
     */
    void modify(CostAuditDTO dto);

    /**
     * 删除费用：物理删除明细 + 汇总
     *
     * @param tabulationId 汇总表ID
     */
    void remove(Long tabulationId);

    /**
     * 批量审核：只处理待审核记录，通过写 2、驳回写 3 并记录驳回原因
     *
     * @param dto 费用ID列表 + 审核结论 + 审核备注
     */
    void approve(CostAuditApproveDTO dto);

    /**
     * 批量关联运单：已有运单的报错，审核驳回的不可关联
     *
     * @param dto 费用ID列表 + 运单ID
     */
    void relateWaybill(CostRelateWaybillDTO dto);

    /**
     * 批量取消关联：仅允许取消待审核/已驳回费用的运单关联
     *
     * @param dto 费用ID列表 + 当前关联的运单ID（用于防误操作校验）
     */
    void cancelWaybill(CostRelateWaybillDTO dto);
}
