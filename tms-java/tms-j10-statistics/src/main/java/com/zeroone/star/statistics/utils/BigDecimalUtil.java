package com.zeroone.star.statistics.utils;

import java.math.BigDecimal;
import java.math.RoundingMode;

/**
 * <p>
 * 描述：销售报表金额与比例计算工具
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
public final class BigDecimalUtil {

    private BigDecimalUtil() {
    }

    /**
     * 空值转为 0
     *
     * @param value 原值
     * @return 非空金额
     */
    public static BigDecimal zeroIfNull(BigDecimal value) {
        return value == null ? BigDecimal.ZERO : value;
    }

    /**
     * 多个金额求和
     *
     * @param values 金额集合
     * @return 求和结果
     */
    public static BigDecimal add(BigDecimal... values) {
        BigDecimal result = BigDecimal.ZERO;
        if (values == null) {
            return result;
        }
        for (BigDecimal value : values) {
            if (value != null) {
                result = result.add(value);
            }
        }
        return result;
    }

    /**
     * 金额相减并指定小数位
     *
     * @param minuend    被减数
     * @param subtrahend 减数
     * @param scale      小数位
     * @return 差值
     */
    public static BigDecimal subtract(BigDecimal minuend, BigDecimal subtrahend, int scale) {
        BigDecimal result = zeroIfNull(minuend).subtract(zeroIfNull(subtrahend));
        return result.setScale(scale, RoundingMode.HALF_UP);
    }

    /**
     * 计算百分比，(分子 / 分母) * 100
     *
     * @param numerator   分子
     * @param denominator 分母
     * @return 百分比数值，分母为 0 时返回 0
     */
    public static BigDecimal dividePercent(BigDecimal numerator, BigDecimal denominator) {
        BigDecimal safeNumerator = zeroIfNull(numerator);
        BigDecimal safeDenominator = zeroIfNull(denominator);
        if (BigDecimal.ZERO.compareTo(safeDenominator) == 0) {
            return BigDecimal.ZERO;
        }
        return safeNumerator.multiply(BigDecimal.valueOf(100))
                .divide(safeDenominator, 2, RoundingMode.HALF_UP);
    }

    /**
     * 计算金额比例，(分子 / 分母)
     *
     * @param numerator   分子
     * @param denominator 分母
     * @return 比例数值，分母为 0 时返回 0
     */
    public static BigDecimal divideAmount(BigDecimal numerator, BigDecimal denominator) {
        BigDecimal safeNumerator = zeroIfNull(numerator);
        BigDecimal safeDenominator = zeroIfNull(denominator);
        if (BigDecimal.ZERO.compareTo(safeDenominator) == 0) {
            return BigDecimal.ZERO;
        }
        return safeNumerator.divide(safeDenominator, 2, RoundingMode.HALF_UP);
    }

    /**
     * 设置金额小数位
     *
     * @param value 金额
     * @param scale 小数位
     * @return 处理后的金额
     */
    public static BigDecimal scale(BigDecimal value, int scale) {
        return zeroIfNull(value).setScale(scale, RoundingMode.HALF_UP);
    }
}
