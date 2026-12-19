package com.zeroone.star.project.vo.j8.transitcost;


import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * 工资信息显示对象，用于在工资填报页面显示工资信息
 * @author smartass
 * @version 1.0
 */
@Schema(description = "工资信息显示对象")
@Data
public class SalaryVO {

    @Schema(description = "司机", example = "谢逊", requiredMode = Schema.RequiredMode.REQUIRED)
    private String driver;

    @Schema(description = "车辆", example = "豫CN478S", requiredMode = Schema.RequiredMode.REQUIRED)
    private String vehicle;

    @Schema(description = "运单", example = "TYD202603280038", requiredMode = Schema.RequiredMode.REQUIRED)
    private String waybillId;

    @Schema(description = "箱号")
    private String boxNum;

    @Schema(description = "高速里程", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private Double highSpeedMileage;

    @Schema(description = "低速里程", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private Double lowSpeedMileage;

    @Schema(description = "GPS公里数/总公里数", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private Double gpsMileage;

    @Schema(description = "用油量", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private Double oilConsumption;

    @Schema(description = "出勤天数", example = "3", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer attendanceDays;

    @Schema(description = "提成工资", example = "3000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private Double commissionSalary;

    @Schema(description = "基本工资", example = "3000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private Double basicSalary;

    @Schema(description = "补助", example = "3000.00")
    private BigDecimal allowance;

    @Schema(description = "小计（提成+基本+补助，服务端计算）", example = "9000.00")
    private BigDecimal salaryTotal;

    @Schema(description = "自有车基本信息ID（行定位键）")
    private Long basicInfoId;

    @Schema(description = "确认状态", example = "已确认")
    private String confirmFlag;
}
