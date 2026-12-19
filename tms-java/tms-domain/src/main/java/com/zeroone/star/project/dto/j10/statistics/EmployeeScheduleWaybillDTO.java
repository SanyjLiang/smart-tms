package com.zeroone.star.project.dto.j10.statistics;

import java.math.BigDecimal;
import lombok.Data;

/**
 * 运营日报中间载体：接收按调度员批量查出的有效运单（当期与去年同期共用），用于汇总运单量与应付金额。
 *
 * @author RecursiveEcho
 */
@Data
public class EmployeeScheduleWaybillDTO {
    private Long waybillId;
    private Long enterpriseId;
    private String enterpriseName;
    private Long scheduleId;
    private BigDecimal payableAmount;
}
