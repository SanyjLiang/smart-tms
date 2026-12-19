package com.zeroone.star.tmsap.enums;

import lombok.AllArgsConstructor;
import lombok.Getter;

@Getter
@AllArgsConstructor
public enum PayOrderTypeEnum {

    CASH(1, "现金"),
    OIL_CARD(2, "油卡");

    private final Integer value;
    private final String desc;

    public boolean equalsValue(Integer val) {
        return val != null && this.value.equals(val);
    }
}