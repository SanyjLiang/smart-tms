package com.zeroone.star.j9.transport.certificate.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 到期提醒时间配置（DO）
 * 对应表：t_expire_reminder_time
 * 业务板块：运输业务 / 到期证件
 *
 * 说明：一个企业一行，config 字段存整串 JSON，形如
 * {"typeList":[{"type":1,"days":3},{"type":2,"days":3}, ...]}
 *
 * @author fengyishi
 */
@Getter
@Setter
@TableName("t_expire_reminder_time")
public class ExpireReminderTimeDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键
     * 表里 id 列是 bigint NOT NULL 且没有 AUTO_INCREMENT，所以用雪花ID由代码生成
     */
    @TableId(value = "id", type = IdType.ASSIGN_ID)
    private Long id;

    /**
     * 企业id（该表的 idx_enterprise_id 是普通索引不是唯一索引，所以查询时取一条即可）
     */
    private Long enterpriseId;

    /**
     * 提醒设置JSON串（列注释写的是"备注"，实际存的就是 {"typeList":[...]}）
     */
    private String config;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;
}
