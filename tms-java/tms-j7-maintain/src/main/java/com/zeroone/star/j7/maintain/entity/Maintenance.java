package com.zeroone.star.j7.maintain.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：车辆保养表 DO，对应数据表 t_maintenance
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 庸人の自扰
 * @version 1.0.0
 */
@Data
@TableName("t_maintenance")
public class Maintenance implements Serializable {
    private static final long serialVersionUID = 1L;
    /**
     * 车辆保养ID
     */
    @TableId(value = "maintenance_id", type = IdType.ASSIGN_ID)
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
    private String maintenancePlant;   // 注意项目里用 Plant 拼写，跟数据库一致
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
    private Integer deletedFlag;
    /**
     * 创建人ID
     */
    private Long createUserId;
    /**
     * 创建人名称
     */
    private String createUserName;
    /**
     * 更新人ID
     */
    private Long updateUserId;
    /**
     * 更新人名称
     */
    private String updateUserName;
    /**
     * 创建时间
     */
    private LocalDateTime createTime;
    /**
     * 更新时间
     */
    private LocalDateTime updateTime;

}
