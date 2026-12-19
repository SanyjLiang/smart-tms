package com.zeroone.star.j9.transport.order.model;

import java.time.LocalDate;
import java.time.LocalDateTime;
import lombok.Data;

/**
 * <p>描述：订单号日周期流水（t_serial_number_record）</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j9
 * @version 1.0.0
 */
@Data
public class OrderSerialRecordRef {

    /** 规则ID。 */
    private Long serialNumberId;

    /** 记录日期。 */
    private LocalDate recordDate;

    /** 最后流水号。 */
    private Long lastNumber;

    /** 最后更新时间。 */
    private LocalDateTime lastTime;

    /** 更新次数。 */
    private Long count;
}
