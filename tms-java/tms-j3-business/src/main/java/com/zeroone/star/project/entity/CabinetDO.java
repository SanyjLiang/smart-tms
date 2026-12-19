package com.zeroone.star.project.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.experimental.Accessors;

import java.io.Serial;
import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：Cabinet 数据库实体类
 * </p>
 * @author 祝鸣泽
 */
@Data
@EqualsAndHashCode(callSuper = false)
@Accessors(chain = true)
@TableName("t_material_cabinet")
public class CabinetDO implements Serializable {
    @Serial
    private static final long serialVersionUID = 1L;

    @TableId(value = "cabinet_id", type = IdType.ASSIGN_ID)
    private Long cabinetId;

    @TableField("cabinet_name")
    private String cabinetName;

    @TableField(value = "enterprise_id", fill = FieldFill.INSERT)
    private Long enterpriseId;

    @TableField("tare")
    private BigDecimal tare;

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