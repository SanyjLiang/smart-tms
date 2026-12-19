package com.zeroone.star.project.vo.j2.sl.ll;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDateTime;
import java.util.Date;

/**
 * <p>
 * 描述：登录日志关键数据VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author shouwang
 * @version 1.0.0
 */


@Schema(description = "登录日志关键数据VO")
@Data
public class LoginLogKeyDataVo {
    /**
     * 登录日志ID（前端不展示，用于详情跳转）
     */
    @Schema(description = "登录日志ID（前端不展示，用于详情跳转）", example = "415",requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonSerialize(using = ToStringSerializer.class)
    private Long loginLogId;

    /**
     * 用户ID
     */
    @Schema(description = "用户ID", example = "1001")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long userId;

    /**
     * 用户名称
     */
    @Schema(description = "用户名称",example = "刘芳",requiredMode = Schema.RequiredMode.REQUIRED)
    private String userName;

    /**
     * 用户类型：1-员工 2-司机 3-货主
     */
    @Schema(description = "用户类型：1-员工 2-司机 3-货主", example = "1",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer userType;

    /**
     * 登录IP
     */
    @Schema(description = "登录IP",example = "192.168.1.1",requiredMode = Schema.RequiredMode.REQUIRED)
    private String loginIp;

    /**
     * IP地区
     */
    @Schema(description = "IP地区", example = "河南郑州",requiredMode = Schema.RequiredMode.REQUIRED)
    private String loginIpRegion;

    /**
     * 登录结果：0成功 1失败 2退出
     */
    @Schema(description = "登录结果：0成功 1失败 2退出",example = "1",requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer loginResult;

    /**
     * 登录时间
     */
    @Schema(description = "登录时间",example = "2025-07-17",requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;



}
