package com.zeroone.star.tmsap.enums;

import java.util.Map;
import java.util.Set;

/**
 * <p>
 * 描述：付款单审核状态常量与允许的状态流转
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j5-ap
 * @version 1.0.0
 */
public final class PayOrderAuditStatus {

    /**
     * 待审核
     */
    public static final int PENDING = 1;

    /**
     * 审核中
     */
    public static final int APPROVING = 2;

    /**
     * 通过
     */
    public static final int APPROVED = 3;

    /**
     * 驳回
     */
    public static final int REJECTED = 4;

    /**
     * 抄送
     */
    public static final int CC = 5;

    /**
     * 撤销
     */
    public static final int CANCELLED = 9;

    /**
     * 允许的状态流转：key 为当前状态，value 为目标状态集合。
     * 9 撤销为终态，不出现在 key 中，即撤销后不允许再变更。
     * 若后续审批流调整流转规则，只改这里即可。
     */
    private static final Map<Integer, Set<Integer>> TRANSITIONS = Map.of(
            PENDING, Set.of(APPROVING, APPROVED, REJECTED, CC, CANCELLED),
            APPROVING, Set.of(APPROVED, REJECTED, CC, CANCELLED),
            CC, Set.of(APPROVED, REJECTED, CANCELLED),
            REJECTED, Set.of(PENDING, APPROVING, CANCELLED),
            APPROVED, Set.of(CANCELLED));

    private PayOrderAuditStatus() {
    }

    /**
     * 判断审核状态取值是否合法（1/2/3/4/5/9）
     *
     * @param status 审核状态
     * @return 合法返回 true
     */
    public static boolean isValid(Integer status) {
        if (status == null) {
            return false;
        }
        return status == CANCELLED || TRANSITIONS.containsKey(status);
    }

    /**
     * 判断是否允许从当前状态流转到目标状态
     *
     * @param from 当前审核状态
     * @param to   目标审核状态
     * @return 允许返回 true
     */
    public static boolean canTransfer(Integer from, Integer to) {
        if (from == null || to == null || from.equals(to)) {
            return false;
        }
        Set<Integer> targets = TRANSITIONS.get(from);
        return targets != null && targets.contains(to);
    }
}
