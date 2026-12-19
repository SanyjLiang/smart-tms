package com.zeroone.star.j9.transport.order.model;

import lombok.Data;

/**
 * <p>描述：订单业务所需的货主只读字段</p>
 * <p>版权：&copy;01星球</p>
 *
 * <p>仅用于订单模块内部的校验与展示，不替代货主模块的完整 DO。</p>
 *
 * @author j9
 * @version 1.0.0
 */
@Data
public class OrderShipperRef {

    /** 货主ID。 */
    private Long shipperId;

    /** 货主全称。 */
    private String consignor;

    /** 货主简称。 */
    private String shortName;

    /** 所属企业ID。 */
    private Long enterpriseId;

    /** 是否禁用。 */
    private Boolean disabledFlag;

    /** 是否删除。 */
    private Boolean deletedFlag;
}
