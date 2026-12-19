package com.zeroone.star.statistics.enums;

import lombok.AllArgsConstructor;
import lombok.Getter;

/**
 * 订单状态
 */
@Getter
@AllArgsConstructor
public enum OrderStatusEnum{

    TRANSPORT(50, "运输中"),

    COMPLETE(60, "已完成"),

    CANCEL(70, "已取消"),
    ;

    private Integer value;

    private String desc;
}