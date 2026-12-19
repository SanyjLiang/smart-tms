package com.zeroone.star.tmsap.enums;

/**
 * <p>
 * 描述：付款单审核状态修改结果
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j5-ap
 * @version 1.0.0
 */
public enum PayOrderAuditResult {

    /**
     * 修改成功（含重复推送同一状态的幂等成功）
     */
    SUCCESS("操作成功"),

    /**
     * 入参为空
     */
    PARAM_INVALID("付款单id和审核状态不能为空"),

    /**
     * 付款单不存在
     */
    NOT_FOUND("付款单不存在"),

    /**
     * 审核状态取值不合法
     */
    INVALID_STATUS("审核状态不合法，仅支持 1待审核 2审核中 3通过 4驳回 5抄送 9撤销"),

    /**
     * 当前状态不允许流转到目标状态
     */
    ILLEGAL_TRANSITION("当前审核状态不允许变更为该状态"),

    /**
     * 并发场景下单据状态已被其他请求修改
     */
    CONFLICT("付款单状态已变化，请刷新后重试");

    private final String message;

    PayOrderAuditResult(String message) {
        this.message = message;
    }

    public String getMessage() {
        return message;
    }

    /**
     * 是否为成功结果
     *
     * @return 成功返回 true
     */
    public boolean isSuccess() {
        return this == SUCCESS;
    }
}
