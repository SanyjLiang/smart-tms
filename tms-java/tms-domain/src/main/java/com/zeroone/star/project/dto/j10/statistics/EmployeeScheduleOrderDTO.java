package com.zeroone.star.project.dto.j10.statistics;

import lombok.Data;

/**
 * 运营日报中间载体：接收批量查出的「未调度且未取消」订单，用于按调度员计数统计异常单量。
 *
 * @author RecursiveEcho
 */
@Data
public class EmployeeScheduleOrderDTO {
    private Long orderId;
    private Long scheduleId;
}
