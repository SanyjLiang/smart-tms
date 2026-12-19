package com.zeroone.star.j1.role.enums;

/**
 * 数据范围业务项枚举。
 *
 * @author aimiu
 * @since 2026-11-27
 */
public enum DataScopeTypeEnum {

    ORDER(1, "订单"),
    WAYBILL(2, "运单");

    private final Integer value;

    private final String name;

    DataScopeTypeEnum(Integer value, String name) {
        this.value = value;
        this.name = name;
    }

    public Integer getValue() {
        return value;
    }

    public String getName() {
        return name;
    }
}
