package com.zeroone.star.bizoffice.service.costapply;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.costapply.CostApplyAddDTO;
import com.zeroone.star.project.query.j4.bizoffice.costapply.CostApplyQuery;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyVO;

import java.util.List;

/**
 * <p>
 * 描述：费用申请 Service 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Seven
 * @version 1.0.0
 */
public interface CostApplyService {

    /**
     * 新建费用申请（主子表关联保存）
     * @param dto 包含主表信息和明细列表的 DTO 对象
     */
    void createCostApply(CostApplyAddDTO dto);

    /**
     * 审核费用申请（通过或拒绝）
     * @param applyId 申请单ID
     * @param status 状态（2通过，3拒绝）
     */
    void auditCostApply(Long applyId, Integer status);

    /**
     * 批量审核费用申请（逐条独立事务，允许部分成功）
     * @param applyIds 申请单ID集合
     * @param status 状态（2通过，3拒绝）
     * @return 审核失败的申请单ID集合，全部成功时为空列表
     */
    List<String> batchAuditCostApply(List<Long> applyIds, Integer status);

    /**
     * 分页查询费用申请列表
      * @param query 查询条件
      * @return 分页查询结果
     */
    PageDTO<CostApplyVO> queryCostApplyList(CostApplyQuery query);

    /**
     * 根据申请编号查询费用详情（主表+明细）
     * @param applyNo 申请编号
     * @return CostApplyDetailVO
     */
    CostApplyDetailVO costApplyDetail(String applyNo);
}
