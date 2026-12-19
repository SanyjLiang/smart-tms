package com.zeroone.star.project.vo.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：费用周报表显示数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j8
 * @version 1.0.0
 */
@Data
@Schema(description = "费用周报表显示数据对象")
public class WeeklyCostVO {

    @ExcelProperty("车辆ID")
    @Schema(description = "车辆ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long vehicleId;

    @ExcelProperty("车牌号")
    @Schema(description = "车牌号", example = "沪A12345", requiredMode = Schema.RequiredMode.REQUIRED)
    private String vehicleNumber;

    @ExcelProperty("周度开始日期")
    @Schema(description = "周度开始日期", example = "2026-11-16", requiredMode = Schema.RequiredMode.REQUIRED)
    private String weekStartDate;

    @ExcelProperty("周度结束日期")
    @Schema(description = "周度结束日期", example = "2026-11-22", requiredMode = Schema.RequiredMode.REQUIRED)
    private String weekEndDate;

    @ExcelProperty("应收运费")
    @Schema(description = "应收运费", example = "50000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal receiveAmount;

    @ExcelProperty("高速里程(公里)")
    @Schema(description = "高速里程，单位：公里", example = "1200.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal highSpeedMileage;

    @ExcelProperty("低速里程(公里)")
    @Schema(description = "低速里程，单位：公里", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal lowSpeedMileage;

    @ExcelProperty("总公里数")
    @Schema(description = "总公里数", example = "1500.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal totalMileage;

    @ExcelProperty("维修费用")
    @Schema(description = "维修费用", example = "800.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal repairAmount;

    @ExcelProperty("保养费用")
    @Schema(description = "保养费用", example = "500.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal maintenanceAmount;

    @ExcelProperty("保险费用")
    @Schema(description = "保险费用", example = "1000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal insuranceAmount;

    @ExcelProperty("审车费用")
    @Schema(description = "审车费用", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal reviewAmount;

    @ExcelProperty("用油量(升)")
    @Schema(description = "用油量，单位：升", example = "450.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal oilConsumption;

    @ExcelProperty("支出")
    @Schema(description = "支出", example = "30000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal expenseAmount;

    @ExcelProperty("利润")
    @Schema(description = "利润", example = "20000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal profitAmount;

    @ExcelProperty("现金费用")
    @Schema(description = "现金费用", example = "2000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal cashAmount;

    @ExcelProperty("专卡油费")
    @Schema(description = "专卡油费", example = "8000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal specialCardOilAmount;

    @ExcelProperty("普卡油费")
    @Schema(description = "普卡油费", example = "6000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal ordinaryCardOilAmount;

    @ExcelProperty("ETC费用")
    @Schema(description = "ETC费用", example = "3000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal etcAmount;

    @ExcelProperty("尿素费用")
    @Schema(description = "尿素费用", example = "600.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal ureaAmount;

    @ExcelProperty("百公里油耗(升/100公里)")
    @Schema(description = "百公里油耗，单位：升/100公里", example = "30.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal oilConsumptionPer100km;

    @ExcelProperty("成本占比(%)")
    @Schema(description = "成本占比，单位：%", example = "60.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal costRatio;

    @ExcelProperty("油耗占比(%)")
    @Schema(description = "油耗占比，单位：%", example = "46.67", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal oilConsumptionRatio;

    @ExcelProperty("尿素占比(%)")
    @Schema(description = "尿素占比，单位：%", example = "2.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal ureaRatio;

    @ExcelProperty("ETC占比(%)")
    @Schema(description = "ETC占比，单位：%", example = "10.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal etcRatio;

    @ExcelProperty("工资占比(%)")
    @Schema(description = "工资占比，单位：%", example = "20.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal salaryRatio;

    @ExcelProperty("其他占比(%)")
    @Schema(description = "其他占比，单位：%", example = "3.33", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal otherRatio;

    @ExcelProperty("利润占比(%)")
    @Schema(description = "利润占比，单位：%", example = "40.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal profitRatio;
}
