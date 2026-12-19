package com.zeroone.star.statistics.enums;

import lombok.AllArgsConstructor;
import lombok.Getter;

/**
 * 货主负责人类型
 */
@Getter
@AllArgsConstructor
public enum PrincipalTypeEnum{

    CUSTOMER_SERVICE(1, "客服"),

    MANAGER(2, "业务负责人")
    ;

    private Integer value;

    private String desc;
}