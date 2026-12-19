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
 * 费用项目 DO，对应表 t_cost_item。
 * </p>
 *
 * @author Sherry
 * @since 2026-11-24
 */
@Data
@EqualsAndHashCode(callSuper = false)
@Accessors(chain = true)
@TableName("t_cost_item")
public class CostItemDO implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "cost_item_id", type = IdType.ASSIGN_ID)
    private Long costItemId;

    @TableField("name")
    private String name;

    @TableField("seq")
    private Integer seq;

    @TableField("type")
    private Integer type;

    @TableField("category")
    private Integer category;

    @TableField("remark")
    private String remark;

    @TableLogic(value = "0", delval = "1")
    @TableField("deleted_flag")
    private Integer deletedFlag;

    @TableField(value = "create_time", fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(value = "update_time", fill = FieldFill.INSERT)
    private LocalDateTime updateTime;

    @TableField(value = "create_user_id", fill = FieldFill.INSERT)
    private Long createUserId;

    @TableField(value = "create_user_name", fill = FieldFill.INSERT)
    private String createUserName;
}
