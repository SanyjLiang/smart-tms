package com.zeroone.star.statistics.constant;

import java.util.Arrays;

/** 运单运输方式枚举，导出 Excel 时翻译中文。@author RecursiveEcho */
public enum WaybillTransportModeEnum {
    LONG_DISTANCE(10, "长途"),
    SHORT_BARGE_INNER(20, "短驳（内部）"),
    SHORT_BARGE_OUTSIDE(30, "短驳（外部）"),
    ADDITIONAL(40, "补单");

    private final int value;
    private final String desc;

    WaybillTransportModeEnum(int value, String desc) {
        this.value = value;
        this.desc = desc;
    }

    public static String getDesc(Integer value) {
        return Arrays.stream(values()).filter(item -> Integer.valueOf(item.value).equals(value))
                .map(item -> item.desc).findFirst().orElse(null);
    }
}
