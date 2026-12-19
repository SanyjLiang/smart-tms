package com.zeroone.star.project.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.experimental.Accessors;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 业务资料-堆场 DO，对应表 t_material_yard
 * </p>
 * @author zhaoyixi
 * @since 2026-11-24
 */
@Data
@EqualsAndHashCode(callSuper = false)
@Accessors(chain = true)
@TableName("t_material_yard")
public class YardDO implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "yard_id", type = IdType.ASSIGN_ID)
    private Long yardId;

    @TableField(value = "enterprise_id", fill = FieldFill.INSERT)
    private Long enterpriseId;

    @TableField("yard_name")
    private String yardName;

    @TableField("yard_code")
    private String yardCode;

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