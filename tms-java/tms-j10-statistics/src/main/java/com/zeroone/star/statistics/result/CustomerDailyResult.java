package com.zeroone.star.statistics.result;

import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.math.BigDecimal;

@Data
@NoArgsConstructor
@AllArgsConstructor
public class CustomerDailyResult {

    private Long shipperId;

    private Long waybillId;

    private Long receiveOrderId;

    private BigDecimal totalAmount;

    private BigDecimal receiveAmount;
}
