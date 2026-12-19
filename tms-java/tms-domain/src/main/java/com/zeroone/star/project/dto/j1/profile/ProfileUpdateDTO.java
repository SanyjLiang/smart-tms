package com.zeroone.star.project.dto.j1.profile;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Pattern;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：修改个人资料DTO（换绑手机号时需携带验证码）
 * 注意：不包含员工ID、登录账号、登录密码，防止越权及敏感数据被覆盖
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j1-MYFeng66
 * @version 1.0.0
 */
@Data
@Schema(description = "修改个人资料DTO")
public class ProfileUpdateDTO {

    /**
     * 员工名称
     */
    @NotBlank(message = "员工名称不能为空")
    @Size(max = 30, message = "员工名称长度不能超过30个字符")
    @Schema(description = "员工名称", example = "零运", requiredMode = Schema.RequiredMode.REQUIRED)
    private String actualName;

    /**
     * 员工性别(0:男, 1:女, 2:其他)
     */
    @NotNull(message = "性别不能为空")
    @Schema(description = "员工性别(0:男, 1:女, 2:其他)", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Byte gender;

    /**
     * 新手机号码（与当前手机号一致时无需携带验证码）
     */
    @Pattern(regexp = "^$|^1[3-9]\\d{9}$", message = "手机号格式不正确")
    @Schema(description = "新手机号码（与当前一致时无需验证码）", example = "13700000001")
    private String phone;

    /**
     * 换绑手机号验证码（phone 与当前手机号不同时必填）
     */
    @Pattern(regexp = "^$|^\\d{6}$", message = "验证码必须是6位数字")
    @Schema(description = "换绑手机号验证码（更换手机号时必填）", example = "123456")
    private String smsCode;

    /**
     * 备注
     */
    @Size(max = 200, message = "备注长度不能超过200个字符")
    @Schema(description = "备注", example = "无")
    private String remark;

    /**
     * 资料版本号：取自「获取个人信息」返回的 updateTime
     * <p>
     * 不传则退化为后写覆盖先写（兼容尚未改造的前端）；传了则按 update_time 做乐观锁，
     * 两个窗口先后提交时，后提交的一方会收到「资料已被其他人修改」而不是静默覆盖。
     * </p>
     */
    @Schema(description = "资料更新时间，用于并发校验；建议直接回传「获取个人信息」的 updateTime",
            example = "2026-11-24T13:01:22")
    private LocalDateTime updateTime;
}
