package com.zeroone.star.project.vo.login;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 图形验证码生成结果。
 */
@Data
@Schema(description = "图形验证码生成结果")
public class CaptchaVO {

    @Schema(description = "验证码唯一标识，校验时需要回传", example = "a1b2c3d4e5f6", requiredMode = Schema.RequiredMode.REQUIRED)
    private String uuid;

    @Schema(description = "验证码图片Base64内容", example = "data:image/png;base64,iVBORw0KGgo...", requiredMode = Schema.RequiredMode.REQUIRED)
    private String imageBase64;

    @Schema(description = "验证码有效期，单位秒", example = "120")
    private Integer expireSeconds;
}
