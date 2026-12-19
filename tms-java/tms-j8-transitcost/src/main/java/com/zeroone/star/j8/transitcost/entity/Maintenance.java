package com.zeroone.star.j8.transitcost.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 车辆保养表
 * </p>
 *
 * @author Violet Evergarden
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("t_maintenance")
public class Maintenance implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 车辆保养表ID
     */
    @TableId("maintenance_id")
    private Long maintenanceId;

    /**
     * 车辆ID
     */
    private Long vehicleId;

    /**
     * 企业ID
     */
    private Long enterpriseId;

    /**
     * 保养人
     */
    private String maintenancePerson;

    /**
     * 保养地点
     */
    private String maintenancePlant;

    /**
     * 备注
     */
    private String remark;

    /**
     * 保养里程
     */
    private BigDecimal mileage;

    /**
     * 保养时间
     */
    private LocalDateTime maintenanceDate;

    /**
     * 下次保养时间
     */
    private LocalDateTime nextMaintenanceDate;

    /**
     * 下次保养里程
     */
    private BigDecimal nextMaintenanceMileage;

    /**
     * 删除状态
     */
    private Byte deletedFlag;

    /**
     * 创建人ID
     */
    private Long createUserId;

    /**
     * 创建人
     */
    private String createUserName;

    /**
     * 更新人ID
     */
    private Long updateUserId;

    /**
     * 更新人
     */
    private String updateUserName;

    /**
     * 创建时间
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
