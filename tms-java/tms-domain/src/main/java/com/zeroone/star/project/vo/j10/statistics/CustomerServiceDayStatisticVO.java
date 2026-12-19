package com.zeroone.star.project.vo.j10.statistics;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>描述：客服日报查询结果</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Data
@Schema(description = "客服日报查询结果")
public class CustomerServiceDayStatisticVO {

    @Schema(description = "员工ID，来源 t_employee.employee_id", example = "1001")
    private Long employeeId;

    @Schema(description = "员工姓名，来源 t_employee.actual_name", example = "张三")
    private String employeeName;

    @Schema(description = "所属部门ID，来源 t_employee.department_id / t_department.department_id", example = "20")
    private Long departmentId;

    @Schema(description = "所属部门名称，来源 t_department.name", example = "客服一部")
    private String departmentName;

    @Schema(description = "业务所属公司，按运单 t_waybill.enterprise_id 关联 t_oa_enterprise.enterprise_name 拼接",
            example = "示例物流有限公司")
    private String enterpriseName;

    @Schema(description = "订单量，统计 t_order.order_id，排除 status 为取消状态的订单", example = "35")
    private Integer orderCount;

    @Schema(description = "运单量，统计 t_waybill.waybill_id，排除 waybill_status 为作废状态的运单", example = "42")
    private Integer waybillCount;

    @Schema(description = "运单应收金额，来源 t_waybill.receive_amount 求和", example = "12500.00")
    private BigDecimal totalReceiveAmount;

    @Schema(description = "运单应付金额，来源 t_waybill.payable_amount 求和", example = "9800.00")
    private BigDecimal totalPayableAmount;

    @Schema(description = "异常订单量，统计 t_order.status 为取消状态的订单数", example = "2")
    private Integer cancelOrderCount;

    @Schema(description = "提交应付单量，统计 t_pay_order.pay_order_id 去重数，排除 pay_order_status 为作废状态",
            example = "30")
    private Integer payOrderCount;

    @Schema(description = "应付金额，来源 t_pay_order.payable_total_amount 求和", example = "9500.00")
    private BigDecimal payableAmount;

    @Schema(description = "去年同期运单量，查询日期减 1 年后统计 t_waybill.waybill_id", example = "38")
    private Integer lastYearWaybillCount;

    @Schema(description = "去年同期运单金额，查询日期减 1 年后对 t_waybill.receive_amount 求和", example = "11000.00")
    private BigDecimal lastYearWaybillAmount;

    @Schema(description = "比例（%），(本期运单量 - 去年同期运单量) / 本期运单量 × 100", example = "10.53")
    private BigDecimal rate;
}
