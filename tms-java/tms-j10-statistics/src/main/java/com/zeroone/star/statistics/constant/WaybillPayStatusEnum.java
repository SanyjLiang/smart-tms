package com.zeroone.star.statistics.constant;

import java.util.Arrays;

/** 运单付款状态枚举，导出 Excel 时翻译中文。@author RecursiveEcho */
public enum WaybillPayStatusEnum {
    NO_APPLY(0, "未申请"),
    WAIT_PAY(10, "未支付"),
    PAID(20, "已支付");

    private final int value;
    private final String desc;

    WaybillPayStatusEnum(int value, String desc) {
        this.value = value;
        this.desc = desc;
    }

    public static String getDesc(Integer value) {
        return Arrays.stream(values()).filter(item -> Integer.valueOf(item.value).equals(value))
                .map(item -> item.desc).findFirst().orElse(null);
    }
}
