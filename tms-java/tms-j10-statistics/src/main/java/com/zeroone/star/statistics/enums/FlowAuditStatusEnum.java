package com.zeroone.star.statistics.enums;

import lombok.AllArgsConstructor;
import lombok.Getter;

/**
 * 流程审核状态
 */
@Getter
@AllArgsConstructor
public enum FlowAuditStatusEnum{

    WAIT(1, "待审核"),

    PROCESSING(2, "审核中"),

    PASS(3, "审核通过"),

    REJECT(4, "审核驳回"),

    ALREADY_CC(5, "已抄送"),

    CANCEL(9, "审核撤销"),
    ;

    private final Integer value;

    private final String desc;
}