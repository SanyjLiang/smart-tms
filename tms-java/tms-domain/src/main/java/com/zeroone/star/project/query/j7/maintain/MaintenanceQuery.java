package com.zeroone.star.project.query.j7.maintain;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "保养查询对象（查询栏条件）")
public class MaintenanceQuery extends PageQuery {

    @Schema(description = "车辆号（模糊匹配）")
    private String vehicleNumber;

    @Schema(description = "保养时间起")
    private LocalDateTime maintenanceDateStart;
    @Schema(description = "保养时间止")
    private LocalDateTime maintenanceDateEnd;

    @Schema(description = "下次保养时间起")
    private LocalDateTime nextMaintenanceDateStart;
    @Schema(description = "下次保养时间止")
    private LocalDateTime nextMaintenanceDateEnd;

    @Schema(description = "保养内容（模糊匹配，子表）")
    private String maintenanceContent;

    @Schema(description = "保养里程起")
    private BigDecimal mileageStart;
    @Schema(description = "保养里程止")
    private BigDecimal mileageEnd;

    @Schema(description = "下次保养里程起")
    private BigDecimal nextMaintenanceMileageStart;
    @Schema(description = "下次保养里程止")
    private BigDecimal nextMaintenanceMileageEnd;

    @Schema(description = "保养人（模糊匹配）")
    private String maintenancePerson;

    @Schema(description = "保养地点（模糊匹配）")
    private String maintenancePlant;

    @Schema(description = "保养备注（模糊匹配）")
    private String remark;

    @Schema(description = "创建人（模糊匹配）")
    private String createUserName;

    @Schema(description = "创建时间起")
    private LocalDateTime createTimeStart;
    @Schema(description = "创建时间止")
    private LocalDateTime createTimeEnd;
}
