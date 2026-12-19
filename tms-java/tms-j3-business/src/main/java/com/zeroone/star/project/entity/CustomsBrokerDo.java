package com.zeroone.star.project.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.experimental.Accessors;

import java.io.Serial;
import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：CustomsBroker 数据库实体类
 * </p>
 * @author 祝鸣泽
 */
@Data
@EqualsAndHashCode(callSuper = false)
@Accessors(chain = true)
@TableName("t_material_customs_broker")
public class CustomsBrokerDo implements Serializable {
    @Serial
    private static final long serialVersionUID = 1L;

    @TableId(value = "customs_broker_id", type = IdType.ASSIGN_ID)
    private Long customsBrokerId;

    @TableField("customs_broker_short_name")
    private String customsBrokerShortName;

    @TableField("customs_broker_code")
    private String customsBrokerCode;

    @TableField("customs_broker_name")
    private String customsBrokerName;

    @TableField("province")
    private String province;

    @TableField("province_name")
    private String provinceName;

    @TableField("city")
    private String city;

    @TableField("city_name")
    private String cityName;

    @TableField("district")
    private String district;

    @TableField("district_name")
    private String districtName;

    @TableField("address")
    private String address;

    @TableField("contact")
    private String contact;

    @TableField("contact_phone")
    private String contactPhone;

    @TableField("remark")
    private String remark;

    @TableField("disabled_flag")
    private Integer disabledFlag;

    @TableLogic(value = "0", delval = "1")
    @TableField("deleted_flag")
    private Integer deletedFlag;

    @TableField(value = "create_user_id", fill = FieldFill.INSERT)
    private Long createUserId;

    @TableField(value = "create_user_name", fill = FieldFill.INSERT)
    private String createUserName;

    @TableField(value = "create_time", fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(value = "update_time", fill = FieldFill.INSERT)
    private LocalDateTime updateTime;

}