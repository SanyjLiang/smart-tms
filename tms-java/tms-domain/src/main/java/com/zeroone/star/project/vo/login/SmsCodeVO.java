package com.zeroone.star.project.vo.login;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 短信验证码发送结果。
 */
@Data
@Schema(description = "短信验证码发送结果")
public class SmsCodeVO {

    @Schema(description = "验证码有效期，单位秒", example = "300")
    private Integer expireSeconds;

    @Schema(description = "允许再次发送的间隔，单位秒", example = "60")
    private Integer resendIntervalSeconds;
}
