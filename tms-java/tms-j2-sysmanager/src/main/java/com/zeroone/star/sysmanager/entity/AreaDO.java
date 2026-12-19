package com.zeroone.star.sysmanager.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 地区数据对象，对应 t_area 表。
 *
 * @author aliaosha
 * @version 1.0.0
 */
@Data
@TableName("t_area")
public class AreaDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 地区编码，数据库主键，非自增，由业务传入。
     */
    @TableId(value = "area_code", type = IdType.INPUT)
    private Long areaCode;

    /**
     * 父级地区编码，0 表示顶级地区。
     */
    @TableField("parent_code")
    private Long parentCode;

    /**
     * 地区名称。
     */
    @TableField("area_name")
    private String areaName;

    /**
     * 地区全称。
     */
    @TableField("full_name")
    private String fullName;

    /**
     * 地区层级：1省、2市、3县区、4街道乡镇。
     */
    private Integer depth;

    /**
     * 更新时间，由 MyBatis-Plus 自动填充。
     */
    @TableField(value = "update_time", fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;

    /**
     * 创建时间，由 MyBatis-Plus 自动填充。
     */
    @TableField(value = "create_time", fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
