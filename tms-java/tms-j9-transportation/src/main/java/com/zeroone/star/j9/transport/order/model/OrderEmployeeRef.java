package com.zeroone.star.j9.transport.order.model;

import lombok.Data;

/**
 * <p>描述：订单业务所需的员工只读字段</p>
 * <p>版权：&copy;01星球</p>
 *
 * <p>仅用于订单模块内部的人员匹配与展示，不替代员工模块的完整 DO。</p>
 *
 * @author j9
 * @version 1.0.0
 */
@Data
public class OrderEmployeeRef {

    /** 员工ID。 */
    private Long employeeId;

    /** 员工姓名。 */
    private String actualName;

    /** 是否禁用。 */
    private Boolean disabledFlag;
}
