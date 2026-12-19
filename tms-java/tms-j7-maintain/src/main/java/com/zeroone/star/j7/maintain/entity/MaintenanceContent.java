package com.zeroone.star.j7.maintain.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@TableName("t_maintenance_content")
public class MaintenanceContent implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "maintenance_content_id", type = IdType.ASSIGN_ID)
    private Long maintenanceContentId;
    private Long maintenanceId;
    private String maintenanceContent;
    private BigDecimal maintenanceAmount;
    private LocalDateTime createTime;
    private LocalDateTime updateTime;
}
