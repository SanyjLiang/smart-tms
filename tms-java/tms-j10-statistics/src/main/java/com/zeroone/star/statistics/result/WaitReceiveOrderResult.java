package com.zeroone.star.statistics.result;

import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.math.BigDecimal;
import java.time.LocalDate;

/**
 * 代收款订单结果集
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
public class WaitReceiveOrderResult {

    private Long receiveOrderId;

    private String receiveOrderNumber;

    private String consignor;

    private BigDecimal totalAmount;

    private BigDecimal verificationAmount;

    private LocalDate accountPeriodDate;

    private Long shipperId;

    private Long employeeId;

    private String actualName;
}
