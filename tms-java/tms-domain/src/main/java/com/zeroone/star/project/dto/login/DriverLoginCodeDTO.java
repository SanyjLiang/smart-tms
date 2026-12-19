package com.zeroone.star.project.dto.login;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * 司机登录短信验证码获取请求。
 */
@Data
@Schema(description = "司机登录短信验证码获取请求")
public class DriverLoginCodeDTO {

    @Schema(description = "企业ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "企业ID不能为空")
    private Long enterpriseId;

    @Schema(description = "司机手机号", example = "13800138000", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "司机手机号不能为空")
    private String telephone;
}
