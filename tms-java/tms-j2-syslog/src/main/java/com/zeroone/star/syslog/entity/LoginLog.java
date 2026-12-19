package com.zeroone.star.syslog.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 用户登录日志
 * </p>
 *
 * @author shouwang
 * @since 2026-11-23
 */
@Getter
@Setter
@ToString
@TableName("t_login_log")
public class LoginLog implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键
     */
    @TableId(value = "login_log_id", type = IdType.ASSIGN_ID)
    private Long loginLogId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 用户id
     */
    private Long userId;

    /**
     * 用户类型
     */
    private Integer userType;

    /**
     * 用户名
     */
    private String userName;

    /**
     * 用户ip
     */
    private String loginIp;

    /**
     * 用户ip地区
     */
    private String loginIpRegion;

    /**
     * user-agent信息
     */
    private String userAgent;

    /**
     * 登录结果：0成功 1失败 2 退出
     */
    private Integer loginResult;

    /**
     * 登录唯一码
     */
    private String uniqueCode;

    /**
     * 登录异常标识
     */
    private Byte loginExceptionFlag;

    /**
     * 备注
     */
    private String remark;

    /**
     * 更新时间
     */
    @TableField(value = "update_time", fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    @TableField(value = "create_time", fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
