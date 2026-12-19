package com.zeroone.star.project.vo.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@Schema(description = "车辆保养数据对象")
public class MaintenanceVO implements Serializable {

    @Schema(description = "保养表ID")
    private Long maintenanceId;
    @Schema(description = "车辆ID")
    private Long vehicleId;
    @Schema(description = "企业ID")
    private Long enterpriseId;
    @Schema(description = "保养人")
    private String maintenancePerson;
    @Schema(description = "保养地点")
    private String maintenancePlant;
    @Schema(description = "备注")
    private String remark;
    @Schema(description = "保养里程")
    private BigDecimal mileage;
    @Schema(description = "保养时间")
    private LocalDateTime maintenanceDate;
    @Schema(description = "下次保养时间")
    private LocalDateTime nextMaintenanceDate;
    @Schema(description = "下次保养里程")
    private BigDecimal nextMaintenanceMileage;
    @Schema(description = "创建人ID")
    private Long createUserId;
    @Schema(description = "创建人")
    private String createUserName;
    @Schema(description = "更新人ID")
    private Long updateUserId;
    @Schema(description = "更新人")
    private String updateUserName;
    @Schema(description = "创建时间")
    private LocalDateTime createTime;
    @Schema(description = "更新时间")
    private LocalDateTime updateTime;
    @Schema(description = "车辆号")
    private String vehicleNumber;
    @Schema(description = "保养内容")
    private String maintenanceContent;

}
