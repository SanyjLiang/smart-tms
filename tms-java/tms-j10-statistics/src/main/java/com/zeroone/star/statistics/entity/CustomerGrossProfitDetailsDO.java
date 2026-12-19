package com.zeroone.star.statistics.entity;

import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：客户毛利明细查询结果（按货主聚合）
 * </p>
 * <p>
 * 字段类型与数据库列类型对应：
 * bigint -> Long，decimal(20,4) -> BigDecimal，count() -> Long，varchar -> String
 * </p>
 *
 * @author j10组-Eye
 * @version 1.0.2
 */
@Data
public class CustomerGrossProfitDetailsDO {

    /** 货主id，t_shipper.shipper_id bigint */
    private Long shipperId;

    /** 货主名称，t_shipper.consignor varchar(50) */
    private String shipperName;

    /** 企业id，t_waybill.enterprise_id bigint */
    private Long enterpriseId;

    /** 应收总额，sum(t_waybill.receive_amount) decimal(20,4) */
    private BigDecimal totalReceived;

    /** 应付总额，sum(t_waybill.payable_amount) decimal(20,4) */
    private BigDecimal totalPayed;

    /** 司机工资，sum(t_waybill.salary_amount) decimal(20,4) */
    private BigDecimal driverWages;

    /** 已开票金额，sum(t_receive_order_waybill.receive_amount) decimal(20,4) */
    private BigDecimal totalInvoices;

    /** 未开票金额 = 应收总额 - 已开票金额，decimal(20,4) */
    private BigDecimal unbilledInvoices;

    /** 自有车应收 */
    private BigDecimal ownedReceived;

    /** 挂靠车应收 */
    private BigDecimal affiliatedReceived;

    /** 外派车应收 */
    private BigDecimal dispatchedReceived;

    /** 自有车应付 */
    private BigDecimal ownedAmount;

    /** 挂靠车应付 */
    private BigDecimal affiliatedAmount;

    /** 外派车应付 */
    private BigDecimal dispatchedAmount;

    /** 自有车单量，count() 返回 bigint */
    private Long ownedVehicles;

    /** 挂靠车单量 */
    private Long affiliatedVehicles;

    /** 外派车单量 */
    private Long dispatchedVehicles;

    /** 总运单量 */
    private Long waybillCount;

    /** 在途费用，sum(t_waybill_cost.cost_amount) decimal(20,4) */
    private BigDecimal inTransitExpenses;

    /** 税金，decimal(20,4) */
    private BigDecimal taxAmount;

    /** 毛利润 = 应收 - 应付 - 税金，decimal(20,4) */
    private BigDecimal totalProfit;

    /** 毛利率（%），Service 计算，保留 2 位小数 */
    private BigDecimal profitPoint;

    /** 业务负责人（销售），group_concat，可多人 */
    private String managerName;
}
