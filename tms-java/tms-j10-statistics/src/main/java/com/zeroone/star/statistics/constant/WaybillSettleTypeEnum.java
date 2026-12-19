package com.zeroone.star.statistics.constant;

import java.util.Arrays;

/** 运单结算类型枚举（司机/车队），导出 Excel 时翻译中文。@author RecursiveEcho */
public enum WaybillSettleTypeEnum {
    DRIVER(10, "司机"),
    FLEET(20, "车队");

    private final int value;
    private final String desc;

    WaybillSettleTypeEnum(int value, String desc) {
        this.value = value;
        this.desc = desc;
    }

    public static String getDesc(Integer value) {
        return Arrays.stream(values()).filter(item -> Integer.valueOf(item.value).equals(value))
                .map(item -> item.desc).findFirst().orElse(null);
    }
}
