package com.zeroone.star.project.vo.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.apache.fesod.sheet.annotation.ExcelProperty;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：单辆车周度费用明细显示数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j8
 * @version 1.0.0
 */
@Data
@Schema(description = "单辆车周度费用明细显示数据对象")
public class WeeklyCostDetailVO {

    @ExcelProperty("自有车费用列表ID")
    @Schema(description = "自有车费用列表ID", example = "2001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long tabulationId;

    @ExcelProperty("运单ID")
    @Schema(description = "运单ID", example = "3001", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Long waybillId;

    @ExcelProperty("运单号")
    @Schema(description = "运单号", example = "TMS-WB-20261116-001", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String waybillNumber;

    @ExcelProperty("车辆ID")
    @Schema(description = "车辆ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long vehicleId;

    @ExcelProperty("车牌号")
    @Schema(description = "车牌号", example = "沪A12345", requiredMode = Schema.RequiredMode.REQUIRED)
    private String vehicleNumber;

    @ExcelProperty("费用日期")
    @Schema(description = "费用日期", example = "2026-11-16", requiredMode = Schema.RequiredMode.REQUIRED)
    private String costDate;

    @ExcelProperty("应收运费")
    @Schema(description = "应收运费", example = "10000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal receiveAmount;

    @ExcelProperty("高速里程(公里)")
    @Schema(description = "高速里程，单位：公里", example = "240.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal highSpeedMileage;

    @ExcelProperty("低速里程(公里)")
    @Schema(description = "低速里程，单位：公里", example = "60.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal lowSpeedMileage;

    @ExcelProperty("总公里数")
    @Schema(description = "总公里数", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal totalMileage;

    @ExcelProperty("维修费用")
    @Schema(description = "维修费用", example = "100.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal repairAmount;

    @ExcelProperty("保养费用")
    @Schema(description = "保养费用", example = "100.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal maintenanceAmount;

    @ExcelProperty("保险费用")
    @Schema(description = "保险费用", example = "200.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal insuranceAmount;

    @ExcelProperty("审车费用")
    @Schema(description = "审车费用", example = "50.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal reviewAmount;

    @ExcelProperty("用油量(升)")
    @Schema(description = "用油量，单位：升", example = "90.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal oilConsumption;

    @ExcelProperty("支出")
    @Schema(description = "支出", example = "6000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal expenseAmount;

    @ExcelProperty("利润")
    @Schema(description = "利润", example = "4000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal profitAmount;

    @ExcelProperty("现金费用")
    @Schema(description = "现金费用", example = "400.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal cashAmount;

    @ExcelProperty("专卡油费")
    @Schema(description = "专卡油费", example = "1600.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal specialCardOilAmount;

    @ExcelProperty("普卡油费")
    @Schema(description = "普卡油费", example = "1200.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal ordinaryCardOilAmount;

    @ExcelProperty("ETC费用")
    @Schema(description = "ETC费用", example = "600.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal etcAmount;

    @ExcelProperty("尿素费用")
    @Schema(description = "尿素费用", example = "120.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal ureaAmount;

    @ExcelProperty("工资费用")
    @Schema(description = "工资费用", example = "1200.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal salaryAmount;

    @ExcelProperty("其他费用")
    @Schema(description = "其他费用", example = "180.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal otherAmount;
}
