package com.zeroone.star.statistics.result;

import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>描述：客服日报-运单统计结果（来源 t_waybill + t_oa_enterprise）</p>
 * <p>连表聚合结果，按客服分组，故放本模块 result 包。</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Data
public class WaybillStatisticResult {

    /** 客服ID，t_waybill.create_user_id */
    private Long customerServiceId;

    /** 运单量，count(waybill_id)，已排除作废状态 */
    private Integer waybillCount;

    /** 运单应收金额合计，sum(receive_amount) */
    private BigDecimal receiveAmount;

    /** 运单应付金额合计，sum(payable_amount) */
    private BigDecimal payableAmount;

    /** 业务所属公司名称（按运单 enterprise_id 关联 t_oa_enterprise 拼接） */
    private String enterpriseNames;
}
