package com.zeroone.star.syslog.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDate;
import java.time.LocalDateTime;

/**
 * <p>
 * 系统更新日志
 * </p>
 *
 * @author 你的名字
 * @since 2026-11-21
 */
@Getter
@Setter
@ToString
@TableName("`t_change_log`")
public class ChangeLog implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 更新日志id */
    @TableId(value = "change_log_id", type = IdType.ASSIGN_ID)
    private Long changeLogId;

    /** 版本 */
    private String version;

    /** 更新类型：1-特大版本功能更新，2-功能更新，3-bug修复 */
    private Integer type;

    /** 发布人 */
    private String publishAuthor;

    /** 发布日期 */
    private LocalDate publicDate;

    /** 更新内容 */
    private String content;

    /** 跳转链接 */
    private String link;

    /** 创建时间 */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /** 更新时间 */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
