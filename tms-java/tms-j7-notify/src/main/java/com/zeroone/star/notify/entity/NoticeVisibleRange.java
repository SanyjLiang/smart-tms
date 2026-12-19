package com.zeroone.star.notify.entity;

import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：OA-通知公告可见范围表 DO，对应数据表 t_notice_visible_range
 * </p>
 * <p>说明：该表无独立主键（联合唯一键 uk_notice_data），不使用 @TableId 注解</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_notice_visible_range")
public class NoticeVisibleRange implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 资讯id
     */
    private Long noticeId;

    /**
     * 数据类型1员工 2部门
     */
    private Integer dataType;

    /**
     * 员工or部门id
     */
    private Long dataId;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;
}
