package com.zeroone.star.statistics.enums;

import lombok.AllArgsConstructor;
import lombok.Getter;

/**
 * 核算状态
 *
 * @author xiaohan
 * @date 2026/11/25 下午5:29
 */
@Getter
@AllArgsConstructor
public enum CheckStatusEnum{

    WAIT_CHECK(1, "待核算"),

    CHECK(2, "已核算"),

    CANCEL(3, "作废"),
    ;

    private final Integer value;

    private final String desc;
}