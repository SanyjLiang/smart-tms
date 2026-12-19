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
 * 系统参数（对应表 t_system_config）
 */
@Data
@TableName("t_system_config")
public class SystemConfig implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 系统参数ID（表里没有 auto_increment，由 MyBatis-Plus 用雪花算法生成，19 位）
     */
    @TableId(value = "system_config_id", type = IdType.ASSIGN_ID)
    private Long systemConfigId;

    /**
     * 参数名称
     */
    private String configName;

    /**
     * 参数键（代码里按它取值，业务上视为唯一）
     */
    private String configKey;

    /**
     * 参数值（可能是普通文本，也可能是一段 JSON，长度不定所以用 text 对应的 String）
     */
    private String configValue;

    /**
     * 备注
     */
    private String remark;

    /**
     * 创建时间（INSERT 时由 MetaObjectHandler 填，只在新增时填一次）
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 上次修改时间（新增和修改都填，库里另有 ON UPDATE 兜底）
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
