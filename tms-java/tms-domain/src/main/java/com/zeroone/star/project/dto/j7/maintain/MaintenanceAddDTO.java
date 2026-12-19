package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.*;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;

@Data
@Schema(description = "新增保养数据对象")
public class MaintenanceAddDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "车辆ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "车辆ID不能为空")
    private Long vehicleId;

    @Schema(description = "企业ID", example = "1")
    private Long enterpriseId;

    @Schema(description = "保养人", example = "张三")
    @Size(max = 100, message = "保养人长度不能超过100")
    private String maintenancePerson;

    @Schema(description = "保养地点", example = "XXXX厂")
    @Size(max = 200, message = "保养地点长度不能超过200")
    private String maintenancePlant;

    @Schema(description = "备注", example = "备注信息")
    @Size(max = 200, message = "备注长度不能超过200")
    private String remark;

    @Schema(description = "保养里程", example = "15000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "保养里程不能为空")
    @DecimalMin(value = "0", message = "保养里程不能为负数")
    @Digits(integer = 18, fraction = 2, message = "保养里程最多18位整数、2位小数")
    private BigDecimal mileage;

    @Schema(description = "保养时间", example = "2026-11-20 10:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "保养时间不能为空")
    private LocalDateTime maintenanceDate;

    @Schema(description = "下次保养时间", example = "2026-12-20 10:00:00")
    private LocalDateTime nextMaintenanceDate;

    @Schema(description = "下次保养里程", example = "20000.00")
    @DecimalMin(value = "0", message = "下次保养里程不能为负数")
    @Digits(integer = 18, fraction = 2, message = "下次保养里程最多18位整数、2位小数")
    private BigDecimal nextMaintenanceMileage;

    @Valid
    @NotEmpty(message = "保养内容明细不能为空")
    @Schema(description = "保养内容明细列表")
    private List<MaintenanceContentDTO> contents;
}
