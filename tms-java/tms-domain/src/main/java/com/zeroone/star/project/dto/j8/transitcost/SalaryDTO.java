package com.zeroone.star.project.dto.j8.transitcost;


import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Pattern;
import lombok.Data;

import java.math.BigDecimal;

/**
 * 工资填报操作传输对象，与运单相关的司机、车辆、箱号等信息不提供字段以供修改，运单号为定位键不可修改
 * @author smartass
 * @version 1.0
 */
@Data
@Schema(description = "工资填报操作传输对象")
public class SalaryDTO {

    @Schema(description = "运单号", example = "TYD202603280019")
    @Pattern(regexp = "^TYD\\d{4}(0[1-9]|1[0-2])(0[1-9]|[12]\\d|3[01])\\d{4}$", message = "运单号格式不正确,参考格式：TYD202603280038")
    private String waybillNumber;

    @Schema(description = "高速里程", example = "300.00")
    private BigDecimal highSpeedMileage;

    @Schema(description = "低速里程", example = "300.00")
    private BigDecimal lowSpeedMileage;

    @Schema(description = "GPS公里数/总公里数", example = "300.00")
    private BigDecimal gpsMileage;

    @Schema(description = "用油量", example = "300.00")
    private BigDecimal oilConsumption;

    @Schema(description = "出勤天数", example = "3")
    private Integer attendanceDays;

    @Schema(description = "提成工资", example = "3000.00")
    private BigDecimal commissionSalary;

    @Schema(description = "基本工资", example = "3000.00")
    private BigDecimal basicSalary;

    @Schema(description = "补助", example = "3000.00")
    private BigDecimal allowance;
}
