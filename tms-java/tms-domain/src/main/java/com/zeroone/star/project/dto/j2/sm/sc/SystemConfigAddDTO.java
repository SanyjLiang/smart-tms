package com.zeroone.star.project.dto.j2.sm.sc;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.Pattern;
import lombok.Data;

@Schema(description = "新增系统参数数据对象")
@Data
public class SystemConfigAddDTO {

    /**
     * 参数名称，库里 config_name NOT NULL
     */
    @Schema(description = "参数名称", example = "万能密码", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "参数名称不能为空")
    private String configName;

    /**
     * 参数键，库里 config_key NOT NULL；代码里按它取值，所以限制字符集
     */
    @Schema(description = "参数键（唯一标识，只能用字母和下划线）", example = "super_password", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "参数键不能为空")
    @Pattern(regexp = "^[A-Za-z_]+$", message = "参数键只能包含字母和下划线")
    private String configKey;

    /**
     * 参数值，库里 config_value text NOT NULL；可能是普通文本，也可能是一段 JSON
     */
    @Schema(description = "参数值，支持 JSON 或普通文本", example = "789321", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "参数值不能为空")
    private String configValue;

    /**
     * 备注，库里 remark 可空，所以不加校验
     */
    @Schema(description = "备注", example = "更新人：管理员")
    private String remark;
}
