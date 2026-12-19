package com.zeroone.star.project.dto.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：费用周报表传输数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j8
 * @version 1.0.0
 */
@Data
@Schema(description = "费用周报表传输数据对象")
public class WeeklyCostDTO {

    @Schema(description = "车辆ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long vehicleId;

    @Schema(description = "车牌号", example = "沪A12345", requiredMode = Schema.RequiredMode.REQUIRED)
    private String vehicleNumber;

    @Schema(description = "周度开始日期", type = "string", format = "date", example = "2026-11-16", requiredMode = Schema.RequiredMode.REQUIRED)
    private String weekStartDate;

    @Schema(description = "周度结束日期", type = "string", format = "date", example = "2026-11-22", requiredMode = Schema.RequiredMode.REQUIRED)
    private String weekEndDate;

    @Schema(description = "应收运费", example = "50000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal receiveAmount;

    @Schema(description = "高速里程，单位：公里", example = "1200.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal highSpeedMileage;

    @Schema(description = "低速里程，单位：公里", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal lowSpeedMileage;

    @Schema(description = "总公里数", example = "1500.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal totalMileage;

    @Schema(description = "维修费用", example = "800.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal repairAmount;

    @Schema(description = "保养费用", example = "500.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal maintenanceAmount;

    @Schema(description = "保险费用", example = "1000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal insuranceAmount;

    @Schema(description = "审车费用", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal reviewAmount;

    @Schema(description = "用油量，单位：升", example = "450.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal oilConsumption;

    @Schema(description = "支出", example = "30000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal expenseAmount;

    @Schema(description = "利润", example = "20000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal profitAmount;

    @Schema(description = "现金费用", example = "2000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal cashAmount;

    @Schema(description = "专卡油费", example = "8000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal specialCardOilAmount;

    @Schema(description = "普卡油费", example = "6000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal ordinaryCardOilAmount;

    @Schema(description = "ETC费用", example = "3000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal etcAmount;

    @Schema(description = "尿素费用", example = "600.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal ureaAmount;

    @Schema(description = "百公里油耗，单位：升/100公里", example = "30.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal oilConsumptionPer100km;

    @Schema(description = "成本占比，单位：%", example = "60.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal costRatio;

    @Schema(description = "油耗占比，单位：%", example = "46.67", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal oilConsumptionRatio;

    @Schema(description = "尿素占比，单位：%", example = "2.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal ureaRatio;

    @Schema(description = "ETC占比，单位：%", example = "10.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal etcRatio;

    @Schema(description = "工资占比，单位：%", example = "20.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal salaryRatio;

    @Schema(description = "其他占比，单位：%", example = "3.33", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal otherRatio;

    @Schema(description = "利润占比，单位：%", example = "40.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal profitRatio;
}
