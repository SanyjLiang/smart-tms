package com.zeroone.star.j9.transport.order.model;

import lombok.Data;

/**
 * <p>描述：订单号生成规则（t_serial_number）</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j9
 * @version 1.0.0
 */
@Data
public class OrderSerialRule {

    /** 规则ID。 */
    private Long serialNumberId;

    /** 业务名称。 */
    private String businessName;

    /** 格式，如 TDD[yyyy][mm][dd][nnnn]。 */
    private String format;

    /** 初始值。 */
    private Integer initNumber;

    /** 上次产生的单号。 */
    private Long lastNumber;
}
