package com.zeroone.star.statistics.enums;

import lombok.AllArgsConstructor;
import lombok.Getter;

/**
 * 开票状态
 *
 * @author xiaohan
 * @date 2026/11/25 下午5:29
 */
@Getter
@AllArgsConstructor
public enum InvoiceStatusEnum{

    WAIT_INVOICE(1, "待开票"),

    INVOICE(2, "已开票"),

    PORTION_INVOICE(3,"部分开票"),

    CANCEL(4, "作废"),
    ;

    private final Integer value;

    private final String desc;
}