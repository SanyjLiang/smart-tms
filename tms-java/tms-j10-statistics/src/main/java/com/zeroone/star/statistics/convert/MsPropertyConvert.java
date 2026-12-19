package com.zeroone.star.statistics.convert;

import java.math.BigDecimal;
import java.math.RoundingMode;
import java.util.List;
import java.util.Objects;
import java.util.stream.Collectors;

public class MsPropertyConvert {

    /**
     * 油卡比例 BigDecimal -> String，向下截断并带百分号
     * 80.00 -> "80%"   81.78 -> "81%"
     */
    public static String rateConvert(BigDecimal rate) {
        if (rate == null) {
            return "0%";
        }
        return rate.setScale(0, RoundingMode.DOWN).toPlainString() + "%";
    }

    /**
     * List<String> -> "元素,元素,元素"
     * 张三,李四,王五
     */
    public static String joinNames(List<String> names) {
        if (names == null || names.isEmpty()) {
            return "";
        }
        return names.stream()
                .filter(Objects::nonNull)
                .map(String::trim)
                .filter(s -> !s.isEmpty())
                .collect(Collectors.joining(","));
    }

    /**
     * Integer列表数据转换
     * @param counts
     * @param index
     * @return
     */
    public static Integer dayValue(List<Integer> counts, int index) {
        if (counts == null || index >= counts.size()) {
            return 0;
        }
        Integer value = counts.get(index);
        return value == null ? 0 : value;
    }
}
