package com.zeroone.star.project.vo.j8.transitcost;

import com.fasterxml.jackson.annotation.JsonInclude;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：成本日报VO（按费用日报页面列逐项展开）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Featheriwit022
 * @version 1.1.0
 */
@Data
@JsonInclude(JsonInclude.Include.ALWAYS)
@Schema(description = "成本日报")
public class CostDailyVO {

    @Schema(description = "成本日报ID（对应 t_car_cost_basic_info.basic_info_id）", example = "1")
    private Long costDailyId;

    @Schema(description = "车牌号", example = "湘A12345")
    private String vehicleNumber;

    @Schema(description = "日期", example = "2026-11-18")
    private String dailyDate;

    // ==================== 运单相关列 ====================

    @Schema(description = "路线（t_waybill.route_name）", example = "深圳-广州")
    private String routeName;

    @Schema(description = "箱号（t_waybill.container_number）", example = "TCLU1234567")
    private String boxNum;

    @Schema(description = "司机姓名（t_employee.actual_name）", example = "张三")
    private String driverName;

    @Schema(description = "备注（t_waybill.remark）", example = "正常")
    private String remark;

    // ==================== 里程与油耗 ====================

    @Schema(description = "高速里程（公里）", example = "120.00")
    private BigDecimal highSpeedMileage;

    @Schema(description = "低速里程（公里）", example = "30.00")
    private BigDecimal lowSpeedMileage;

    @Schema(description = "总里程（公里）= 高速 + 低速", example = "150.00")
    private BigDecimal totalMileage;

    @Schema(description = "油耗（升）", example = "120.00")
    private BigDecimal oilConsumption;

    @Schema(description = "油耗（升/100公里）= 油耗 ÷ 总里程 × 100", example = "80.00")
    private BigDecimal oilConsumptionPer100km;

    @Schema(description = "油耗（元/公里）= 油费支出 ÷ 总里程", example = "1.20")
    private BigDecimal oilCostPerKm;

    @Schema(description = "尿素耗（元/公里）= 尿素支出 ÷ 总里程", example = "0.10")
    private BigDecimal ureaCostPerKm;

    @Schema(description = "运费（元/公里）= 应收运费 ÷ 总里程", example = "6.67")
    private BigDecimal freightPerKm;

    // ==================== 工资（5 列拆分）====================

    @Schema(description = "提成工资", example = "1000.0000")
    private BigDecimal commissionSalary;

    @Schema(description = "基本工资", example = "2000.0000")
    private BigDecimal basicSalary;

    @Schema(description = "补助", example = "500.0000")
    private BigDecimal allowance;

    @Schema(description = "出勤天数", example = "20")
    private Integer attendanceDays;

    @Schema(description = "工资小计", example = "3500.0000")
    private BigDecimal salaryTotal;

    @Schema(description = "工资（合计，兼容旧字段，等同 salaryTotal）", example = "3500.0000")
    private BigDecimal salary;

    // ==================== 支出（7 列拆分）====================

    @Schema(description = "现金开支（费用台账 module_type=3）", example = "200.00")
    private BigDecimal cashExpense;

    @Schema(description = "油费支出（module_type=4）", example = "800.00")
    private BigDecimal oilExpense;

    @Schema(description = "ETC 支出（module_type=5）", example = "300.00")
    private BigDecimal etcExpense;

    @Schema(description = "尿素支出（module_type=6）", example = "100.00")
    private BigDecimal ureaExpense;

    @Schema(description = "维修费（t_repair_content.repair_amount 合计）", example = "400.00")
    private BigDecimal repairExpense;

    @Schema(description = "保养费（t_maintenance_content.maintenance_amount 合计）", example = "300.00")
    private BigDecimal maintenanceExpense;

    @Schema(description = "保险费（t_insurance.policy_insurance_amount）", example = "500.00")
    private BigDecimal insuranceExpense;

    @Schema(description = "审车费（t_review.review_amount）", example = "200.00")
    private BigDecimal reviewExpense;

    @Schema(description = "开支小计（上述 8 项之和）", example = "2800.00")
    private BigDecimal expenseSubtotal;

    @Schema(description = "支出（合计，兼容旧字段，等同 expenseSubtotal）", example = "2800.00")
    private BigDecimal expense;

    // ==================== 油卡（2 列拆分）====================

    @Schema(description = "车辆油卡-专卡（t_car_cost_oil_pay.fuel_type=1）", example = "1000.0000")
    private BigDecimal specialCardOilAmount;

    @Schema(description = "车辆油卡-普卡（t_car_cost_oil_pay.fuel_type=2）", example = "800.0000")
    private BigDecimal ordinaryCardOilAmount;

    @Schema(description = "油卡金额（合计，兼容旧字段）", example = "1800.0000")
    private BigDecimal oilCardAmount;

    @Schema(description = "油卡充值（t_car_cost_oil_card_receive.amount 合计）", example = "2000.0000")
    private BigDecimal oilCardRecharge;

    @Schema(description = "加油金额（t_car_cost_oil_pay.amount 合计）", example = "1800.0000")
    private BigDecimal refuelAmount;

    @Schema(description = "现金加油金额（t_car_cost_oil_pay.pay_mode=1）", example = "200.0000")
    private BigDecimal cashRefuelAmount;

    @Schema(description = "初始余额（当前无数据来源，暂返回 0，需产品确认口径）", example = "0")
    private BigDecimal initialBalance;

    @Schema(description = "油卡余额 = 初始余额 + 油卡充值 - 加油金额", example = "200.0000")
    private BigDecimal oilCardBalance;

    // ==================== 现金 ====================

    @Schema(description = "初始现金（当前无数据来源，暂返回 0，需产品确认口径）", example = "0")
    private BigDecimal initialCash;

    @Schema(description = "领取出车款（t_car_cost_cash_receive.amount 合计）", example = "1000.0000")
    private BigDecimal drawCash;

    @Schema(description = "现金余额 = 初始现金 + 领取出车款 - 现金开支 - 现金加油", example = "600.0000")
    private BigDecimal cashBalance;

    // ==================== 其他 ====================

    @Schema(description = "运费毛利", example = "2000.00")
    private BigDecimal freightGrossProfit;

    @Schema(description = "确认状态：0-未确认 1-已确认", example = "0")
    private Integer confirmFlag;
}
