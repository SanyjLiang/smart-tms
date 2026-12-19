package com.zeroone.star.statistics.enums;

import lombok.AllArgsConstructor;
import lombok.Getter;

/**
 * 运单结算类型
 */
@Getter
@AllArgsConstructor
public enum WaybillSettleModeEnum{

    ARRIVE_PAY(10, "到付"),

    MONTH_SETTLE(20, "月结"),
    ;

    private Integer value;

    private String desc;
}