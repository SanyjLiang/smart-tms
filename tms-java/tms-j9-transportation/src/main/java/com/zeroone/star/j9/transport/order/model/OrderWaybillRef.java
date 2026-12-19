package com.zeroone.star.j9.transport.order.model;

import lombok.Data;

/**
 * <p>描述：订单改货主时需要校验的运单只读字段</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j9
 * @version 1.0.0
 */
@Data
public class OrderWaybillRef {

    /** 运单ID。 */
    private Long waybillId;

    /** 订单ID。 */
    private Long orderId;

    /** 运单号。 */
    private String waybillNumber;

    /** 是否已提交应收核算。 */
    private Boolean submitReceiveFlag;

    /** 运单状态：10待接单 20运输中 30运输完成 50作废。 */
    private Integer waybillStatus;
}
