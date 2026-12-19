package com.zeroone.star.statistics.result;

import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>描述：客服日报-付款单统计结果（来源 t_pay_order）</p>
 * <p>连表聚合结果，按客服分组，故放本模块 result 包。</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Data
public class PayOrderStatisticResult {

    /** 客服ID，t_pay_order.create_user_id */
    private Long customerServiceId;

    /** 提交应付单量，count(distinct pay_order_id)，已排除作废状态 */
    private Integer payOrderCount;

    /** 应付金额合计，sum(payable_total_amount) */
    private BigDecimal payableAmount;
}
