package com.zeroone.star.project.vo.j2.sl.ll;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.math.BigInteger;
import java.time.LocalDateTime;
import java.util.Date;

/**
 * <p>
 * 描述：登录日志详情数据
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author shouwang
 * @version 1.0.0
 */

@Schema(description = "登录日志详情数据")
@Data
public class LoginLogVo {

    /**
     * 登录日志ID
     */
    @Schema(description = "登录日志ID",example = "415",requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonSerialize(using = ToStringSerializer.class)
    private Long loginLogId;
    /**
     * 用户ID
     */
    @Schema(description = "用户ID",example = "1001",requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonSerialize(using = ToStringSerializer.class)
    private Long userId;
    /**
     * 用户名
     */
    @Schema(description = "用户名",example = "刘芳",requiredMode = Schema.RequiredMode.REQUIRED)
    private String userName;
    /**
     * 用户类型
     */
    @Schema(description = "用户类型",example = "1",requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer userType;
    /**
     * 登录IP
     */
    @Schema(description = "登录IP",example = "192.168.1.1",requiredMode = Schema.RequiredMode.REQUIRED)
    private String loginIp;
    /**
     * IP地区
     */
    @Schema(description = "IP地区",example = "192.168.1.1",requiredMode = Schema.RequiredMode.REQUIRED)
    private String loginIpRegion;
    /**
     * User-agent信息
     */
    @Schema(description = "User-agent信息",example = "Chrome",requiredMode = Schema.RequiredMode.REQUIRED)
    private String userAgent;
    /**
     * 登录结果: 0-成功，1-失败 2-退出
     */
    @Schema(description = "登录结果: 0-成功，1-失败 2-退出",example = "1",requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer loginResult;
    /**
     * 登录唯一码
     */
    @Schema(description = "登录唯一码",example = "dsnicnivwcwc-dcde-cec",requiredMode = Schema.RequiredMode.REQUIRED)
    private String uniqueCode;
    /**
     * 登录异常标识
     */
    @Schema(description = "登录异常标识",example = "1",requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer loginExceptionFlag;
    /**
     * 备注
     */
    @Schema(description = "备注",example = "登录成功",requiredMode = Schema.RequiredMode.REQUIRED)
    private String remark;
    /**
     * 更新时间
     */
    @Schema(description = "更新时间",example = "2025-07-18",requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime updateTime;
    /**
     * 登录时间
     */
    @Schema(description = "登录时间",example = "2025-07-17",requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;

}
