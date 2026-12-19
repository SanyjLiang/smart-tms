package com.zeroone.star.statistics.result;

import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;


/**
 * 客服运单统计结果集
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
public class CustomerWaybillCountResult {

    private Long createUserId;

    private String businessTypeName;

    private Integer waybillAmount;

    private Integer dateIndex;

}
