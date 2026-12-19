package com.zeroone.star.j8.receivable.entity;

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
 * 单号生成器定义表
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
@Getter
@Setter
@ToString
@TableName("t_serial_number")
public class TSerialNumber implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "serial_number_id", type = IdType.ASSIGN_ID)
    private Long serialNumberId;

    /**
     * 业务名称
     */
    private String businessName;

    /**
     * 格式[yyyy]表示年,[mm]标识月,[dd]表示日,[nnn]表示三位数字
     */
    private String format;

    /**
     * 规则格式。none没有周期, year 年周期, month月周期, day日周期
     */
    private String ruleType;

    /**
     * 初始值
     */
    private Integer initNumber;

    /**
     * 步长随机数
     */
    private Integer stepRandomRange;

    /**
     * 备注
     */
    private String remark;

    /**
     * 上次产生的单号, 默认为空
     */
    private Long lastNumber;

    /**
     * 上次产生的单号时间
     */
    private LocalDateTime lastTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
