package com.zeroone.star.project.dto.j2.sm.em;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * 企业启用、禁用请求数据。
 */
@Data
@Schema(description = "企业启禁用传输数据对象")
public class EnterpriseStatusDTO {

    @NotNull(message = "企业禁用状态不能为空")
    @Min(value = 0, message = "企业禁用状态只能为0或1")
    @Max(value = 1, message = "企业禁用状态只能为0或1")
    @Schema(
            description = "禁用状态：0启用，1禁用",
            example = "1",
            requiredMode = Schema.RequiredMode.REQUIRED
    )
    private Integer disabledFlag;

    @Min(value = 0, message = "版本号不能小于0")
    @Schema(
            description = "企业版本号，待版本迁移与接口约定确认后启用",
            example = "5"
    )
    private Long version;
}