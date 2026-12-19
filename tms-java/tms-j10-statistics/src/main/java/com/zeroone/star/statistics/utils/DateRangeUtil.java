package com.zeroone.star.statistics.utils;

import java.time.LocalDate;

/**
 * <p>
 * 描述：销售报表日期范围工具
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
public final class DateRangeUtil {

    private DateRangeUtil() {
    }

    /**
     * 校验日期范围，最多只允许查询一个自然月
     *
     * @param startDate 开始日期
     * @param endDate   结束日期
     */
    public static void checkOneMonth(LocalDate startDate, LocalDate endDate) {
        if (startDate == null || endDate == null) {
            throw new IllegalArgumentException("请选择查询时间");
        }
        if (startDate.getYear() != endDate.getYear()
                || startDate.getMonthValue() != endDate.getMonthValue()) {
            throw new IllegalArgumentException("最多只支持一个月内的查询");
        }
    }

    /**
     * 获取去年同日期
     *
     * @param date 日期
     * @return 去年同日期
     */
    public static LocalDate minusOneYear(LocalDate date) {
        return date == null ? null : date.minusYears(1);
    }
}
