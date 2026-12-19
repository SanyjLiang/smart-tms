package com.zeroone.star.project.dto.j2.sl.ll;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.*;
import lombok.Data;
/**
 * <p>
 * 描述：新增登录日志参数
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author shouwang
 * @version 1.0.0
 */

@Data
@Schema(description = "新增登录日志参数")
public class LoginLogAddDTO {

    /*
     * 企业id
     */
    @Schema(description = "企业id", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "企业id不能为空")
    private Long enterpriseId;

    /**
     * 用户id
     */
    @Schema(description = "用户id", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "用户id不能为空")
    private Long userId;

    /**
     * 用户名
     */
    @Schema(description = "用户名", requiredMode = Schema.RequiredMode.REQUIRED, example = "刘芳")
    @NotBlank(message = "用户名不能为空")
    @Size(max = 1000, message = "用户名最长1000字符")
    private String userName;

    /**
     * 用户类型 int NOT NULL：1-员工 2-司机 3-货主
     */
    @Schema(description = "用户类型：1-员工 2-司机 3-货主",
            requiredMode = Schema.RequiredMode.REQUIRED, example = "1")
    @NotNull(message = "用户类型不能为空")
    private Integer userType;

    /**
     * 登录IP
     */
    @Schema(description = "登录IP", example = "192.168.1.108")
    @Size(max = 1000, message = "登录IP最长1000字符")
    private String loginIp;

    /**
     * 登录IP地区
     */
    @Schema(description = "登录IP地区", example = "河南郑州")
    @Size(max = 1000, message = "IP地区最长1000字符")
    private String loginIpRegion;

    /**
     * User-Agent信息
     */
    @Schema(description = "User-Agent信息", example = "Chrome/126.0.0.0")
    private String userAgent;

    /**
     * 登录结果：0成功 1失败 2退出
     */
    @Schema(description = "登录结果：0成功 1失败 2退出", requiredMode = Schema.RequiredMode.REQUIRED, example = "1")
    @NotNull(message = "登录结果不能为空")
    @Min(value = 0, message = "登录结果非法")
    @Max(value = 2, message = "登录结果非法")
    private Integer loginResult;

    /**
     * 登录唯一码，不传则服务端自动生成
     */
    @Schema(description = "登录唯一码，不传则服务端自动生成", example = "a3f8d2c1-7b4e-4a1f-9c2d-5e6f7a8b9c0d")
    @Size(max = 100, message = "登录唯一码最长100字符")
    private String uniqueCode;

    /**
     * 登录异常标识：0正常 1异常，不传默认0
     */
    @Schema(description = "登录异常标识：0正常 1异常，不传默认0", example = "0")
    @Min(value = 0, message = "登录异常标识非法")
    @Max(value = 1, message = "登录异常标识非法")
    private Integer loginExceptionFlag;

    /**
     * 备注
     */
    @Schema(description = "备注", example = "登录成功")
    @Size(max = 2000, message = "备注最长2000字符")
    private String remark;
}
