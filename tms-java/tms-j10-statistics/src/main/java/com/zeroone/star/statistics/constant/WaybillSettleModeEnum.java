package com.zeroone.star.statistics.constant;

import java.util.Arrays;

/** 运单结算方式枚举，导出 Excel 时翻译中文。@author RecursiveEcho */
public enum WaybillSettleModeEnum {
    ARRIVE_PAY(10, "到付"),
    MONTH_PAY(40, "到付"),
    MONTH_SETTLE(20, "挂靠车月结"),
    ARRIVE_MONTH_PAY(50, "外调车月结"),
    SELF_VEHICLE_SETTLE(30, "自有车结算");

    private final int value;
    private final String desc;

    WaybillSettleModeEnum(int value, String desc) {
        this.value = value;
        this.desc = desc;
    }

    public static String getDesc(Integer value) {
        return Arrays.stream(values()).filter(item -> Integer.valueOf(item.value).equals(value))
                .map(item -> item.desc).findFirst().orElse(null);
    }
}
