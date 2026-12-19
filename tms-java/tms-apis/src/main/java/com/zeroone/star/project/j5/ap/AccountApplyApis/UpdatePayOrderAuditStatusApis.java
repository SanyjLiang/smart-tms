package com.zeroone.star.project.j5.ap.AccountApplyApis;

import com.zeroone.star.project.vo.JsonVO;

/**
 * <p>
 * 描述：修改付款单审核状态接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * <p>
 * 说明：用于审批过程中修改付款单的审核状态，会被审批流及其他模块调用，
 * 因此接口内部做了状态取值校验、状态流转校验与重复回调的幂等处理。
 * 注意与「修改运单审核状态」区分，故接口名带上 PayOrder。
 * </p>
 * @author j5-ap
 * @version 1.0.0
 */
public interface UpdatePayOrderAuditStatusApis {

    /**
     * 修改付款单审核状态
     *
     * @param payOrderId  付款单id
     * @param auditStatus 目标审核状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销
     * @return 操作结果，失败时 message 为具体原因
     */
    JsonVO<Void> updatePayOrderAuditStatus(Long payOrderId, Integer auditStatus);
}
