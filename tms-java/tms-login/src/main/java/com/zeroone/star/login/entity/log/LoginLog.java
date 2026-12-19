package com.zeroone.star.login.entity.log;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 登录日志实体，对应 t_login_log 表。
 */
@Data
@TableName("t_login_log")
public class LoginLog implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "login_log_id", type = IdType.INPUT)
    private Long loginLogId;
    private Long enterpriseId;
    private Long userId;
    private Integer userType;
    private String userName;
    private String loginIp;
    private String loginIpRegion;
    private String userAgent;
    private Integer loginResult;
    private String uniqueCode;
    private Integer loginExceptionFlag;
    private String remark;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
