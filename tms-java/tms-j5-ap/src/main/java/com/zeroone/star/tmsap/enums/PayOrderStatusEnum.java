package com.zeroone.star.tmsap.enums;

import lombok.AllArgsConstructor;
import lombok.Getter;

@Getter
@AllArgsConstructor
public enum PayOrderStatusEnum {

    NO_APPLY(0, "未申请"),
    NO_PAY(10, "未支付"),
    PAID(20, "已支付"),
    PAY_FAIL(25, "支付失败"),
    CANCEL(50, "作废");

    private final Integer value;
    private final String desc;

    public boolean equalsValue(Integer val) {
        return val != null && this.value.equals(val);
    }
}