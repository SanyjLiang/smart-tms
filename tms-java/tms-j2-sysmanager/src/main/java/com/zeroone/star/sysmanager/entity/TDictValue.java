package com.zeroone.star.sysmanager.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 字典-value表
 * </p>
 *
 * @author blue
 * @since 2026-11-18
 */
@Getter
@Setter
@ToString
@TableName("t_dict_value")
public class TDictValue implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 字典-value-id
     */
    @TableId(value = "dict_value_id", type = IdType.ASSIGN_ID)
    private Long dictValueId;

    /**
     * 字典-key-id
     */
    private Long dictKeyId;

    /**
     * 编码
     */
    private String valueCode;

    /**
     * 名称
     */
    private String valueName;

    /**
     * 备注
     */
    private String remark;

    /**
     * 排序
     */
    private Integer sort;

    /**
     * 删除状态
     */
    private Byte deletedFlag;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
