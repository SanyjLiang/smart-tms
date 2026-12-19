package com.zeroone.star.login.entity.driver;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 司机企业关联实体，对应 t_driver_enterprise 表。
 */
@Data
@TableName("t_driver_enterprise")
public class DriverEnterprise implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "driver_enterprise_id", type = IdType.INPUT)
    private Long driverEnterpriseId;
    private Long driverId;
    private Long enterpriseId;
    private Integer businessMode;
    private LocalDateTime createTime;
    private LocalDateTime updateTime;
}
