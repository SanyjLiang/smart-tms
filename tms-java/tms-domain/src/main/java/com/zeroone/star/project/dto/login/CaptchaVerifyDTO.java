package com.zeroone.star.project.dto.login;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import lombok.Data;

/**
 * 图形验证码校验请求。
 */
@Data
@Schema(description = "验证码校验请求")
public class CaptchaVerifyDTO {

    @Schema(description = "验证码唯一标识", example = "a1b2c3d4e5f6", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "验证码唯一标识不能为空")
    private String uuid;

    @Schema(description = "用户输入的四位数字验证码", example = "5827", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "验证码答案不能为空")
    private String code;
}
