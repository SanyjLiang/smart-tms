package com.zeroone.star.j8.transitcost.bo;

import lombok.Data;

/**
 * <p>
 * 运单校验信息（工资校验链轻量载体，非表列映射）
 * </p>
 *
 * @author 七洛1037
 * @since 2026-11-23
 */
@Data
public class WaybillCheckBO {

    /**
     * 运单id
     */
    private Long waybillId;

    /**
     * 运单号
     */
    private String waybillNumber;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 运单状态（50=作废）
     */
    private Integer waybillStatus;
}
