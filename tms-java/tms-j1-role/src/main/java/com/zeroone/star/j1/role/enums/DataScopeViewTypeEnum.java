package com.zeroone.star.j1.role.enums;

/**
 * 数据可见范围枚举。
 *
 * @author aimiu
 * @since 2026-11-27
 */
public enum DataScopeViewTypeEnum {

    ME(0, "本人"),
    DEPARTMENT(1, "本部门"),
    DEPARTMENT_AND_SUB(2, "本部门及下属子部门"),
    ALL(10, "全部");

    private final Integer value;

    private final String name;

    DataScopeViewTypeEnum(Integer value, String name) {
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
