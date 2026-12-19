package com.zeroone.star.notify.entity;

import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：OA-通知公告浏览记录表 DO，对应数据表 t_notice_view_record
 * </p>
 * <p>说明：该表主键为复合主键（notice_id, employee_id），MyBatis-Plus 不支持复合主键映射，
 * 这里不使用 @TableId 注解，后续业务开发时按普通条件处理</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_notice_view_record")
public class NoticeViewRecord implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 通知公告id（复合主键之一）
     */
    private Long noticeId;

    /**
     * 员工id（复合主键之一）
     */
    private Long employeeId;

    /**
     * 查看次数
     */
    private Integer pageViewCount;

    /**
     * 首次ip
     */
    private String firstIp;

    /**
     * 首次用户设备等标识
     */
    private String firstUserAgent;

    /**
     * 最后一次ip
     */
    private String lastIp;

    /**
     * 最后一次用户设备等标识
     */
    private String lastUserAgent;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;
}
