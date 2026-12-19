package com.zeroone.star.statistics.enums;

import lombok.AllArgsConstructor;
import lombok.Getter;

/**
 * 运单状态
 */
@Getter
@AllArgsConstructor
public enum WaybillStatusEnum {

    WAIT_RECEIVE(10, "待接单"),

    TRANSPORT(20, "运输中"),

    COMPLETE(30, "运输完成"),

    CANCEL(50, "作废"),
    ;

    private Integer value;

    private String desc;
}