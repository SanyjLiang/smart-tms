package com.zeroone.star.statistics.constant;

/** 运单费用分类：运营日报用它区分油卡(15)与派车费(非15)。@author RecursiveEcho */
public enum CostItemCategoryEnum {
    FREIGHT_COST(1), EXCEPTION_COST(10), OIL_CARD_COST(15), OTHER(100);

    private final int value;

    CostItemCategoryEnum(int value) {
        this.value = value;
    }

    public boolean equalsValue(Integer value) {
        return Integer.valueOf(this.value).equals(value);
    }
}
