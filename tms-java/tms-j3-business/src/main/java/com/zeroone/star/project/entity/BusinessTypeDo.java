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
 * 业务资料-业务类型 DO，对应表 t_material_business_type
 * </p>
 *
 * @author j3
 * @since 2026-11-23
 */
@Data
@EqualsAndHashCode(callSuper = false)
@Accessors(chain = true)
@TableName("t_material_business_type")
public class BusinessTypeDo implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "business_type_id", type = IdType.ASSIGN_ID)
    private Long businessTypeId;

    @TableField("business_type_name")
    private String businessTypeName;

    @TableField("business_type_code")
    private String businessTypeCode;

    @TableField(value = "enterprise_id", fill = FieldFill.INSERT)
    private Long enterpriseId;

    @TableField("trip_type")
    private Integer tripType;

    @TableField("default_flag")
    private Integer defaultFlag;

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
