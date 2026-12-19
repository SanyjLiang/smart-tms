package com.zeroone.star.statistics.result;

import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.math.BigDecimal;

/**
 * 油卡比例查询结果集
 */
@Data
@NoArgsConstructor
@AllArgsConstructor
public class OilCardRateResult {

    /**
     * 员工Id
     */
    private Long employeeId;

    /**
     * 应付总金额
     */
    private BigDecimal payableAmount;

    /**
     * 油卡充值金额
     */
    private BigDecimal oilCardRechargeAmount;
}
