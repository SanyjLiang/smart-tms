package com.zeroone.star.project.dto.j2.sm.sc;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

@Schema(description = "修改系统参数数据对象")
@Data
public class SystemConfigUpdateDTO {

    /**
     * 主键，定位要改哪一条；库里 system_config_id bigint NOT NULL，没有自增
     * 注意：这里用 @NotNull 不是 @NotBlank，因为它是 Long 不是字符串
     */
    @Schema(description = "系统参数ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "系统参数ID不能为空")
    private Long systemConfigId;

    /**
     * 参数名称
     */
    @Schema(description = "参数名称", example = "万能密码", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "参数名称不能为空")
    private String configName;

    /**
     * 参数值
     * 刻意没有 configKey：原型写明参数键是唯一标识，编辑时不可修改
     */
    @Schema(description = "参数值，支持 JSON 或普通文本", example = "789321", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "参数值不能为空")
    private String configValue;

    /**
     * 备注，库里可空
     */
    @Schema(description = "备注", example = "更新人：管理员")
    private String remark;
}
