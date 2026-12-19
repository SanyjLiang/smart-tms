package com.zeroone.star.statistics.result;

import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.math.BigDecimal;

/**
 * 核销金额结果集
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
public class VerificationAmountResult {

    private Long receiveOrderId;

    private BigDecimal verificationAmount;
}
