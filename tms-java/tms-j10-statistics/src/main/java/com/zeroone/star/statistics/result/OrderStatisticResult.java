package com.zeroone.star.statistics.result;

import lombok.Data;

/**
 * <p>描述：客服日报-订单统计结果（来源 t_order）</p>
 * <p>连表聚合结果，按客服分组，故放本模块 result 包。</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Data
public class OrderStatisticResult {

    /** 客服ID，t_order.create_user_id */
    private Long customerServiceId;

    /** 订单总量（不排除状态），供后续区分取消/正常 */
    private Integer orderCount;

    /** 已取消订单量，t_order.status = 70 */
    private Integer cancelOrderCount;
}
