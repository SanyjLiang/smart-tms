package com.zeroone.star.sysmanager.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 字典-key表
 * </p>
 *
 * @author zlc
 * @since 2026-11-24
 */
@Getter
@Setter
@ToString
@TableName("t_dict_key")
public class TDictKey implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "dict_key_id", type = IdType.ASSIGN_ID)
    private Long dictKeyId;

    /**
     * 编码
     */
    private String keyCode;

    /**
     * 名称
     */
    private String keyName;

    /**
     * 备注
     */
    private String remark;

    /**
     * 删除状态
     */
    private Byte deletedFlag;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
