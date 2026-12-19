package com.zeroone.star.oauth2.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;

/**
 * 司机实体，对应 t_driver 表。
 */
@Data
@TableName("t_driver")
public class Driver implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "driver_id", type = IdType.INPUT)
    private Long driverId;
    private Long enterpriseId;
    private String driverName;
    private String telephone;
    private Integer gender;
    private Integer status;
    private Integer auditStatus;
    private Integer deletedFlag;
}
