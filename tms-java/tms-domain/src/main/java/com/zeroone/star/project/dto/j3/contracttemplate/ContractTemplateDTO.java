package com.zeroone.star.project.dto.j3.contracttemplate;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;
import java.io.Serializable;

/**
 * <p>
 * 描述：合同模板数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "合同模板数据对象")
public class ContractTemplateDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @NotNull(message = "template_id不能为空")
    @Positive(message = "template_id必须大于0")
    @Schema(description = "模板ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long templateId;

    @NotBlank(message = "模板名称不能为空")
    @Size(max = 100, message = "模板名称长度不能超过100")
    @Schema(description = "模板名称", example = "标准出口运输合同", requiredMode = Schema.RequiredMode.REQUIRED)
    private String templateName;

    @NotBlank(message = "模板内容不能为空")
    @Schema(description = "模板内容", example = "甲方：{{companyName}}；乙方：{{carrierName}}；运输条款……", requiredMode = Schema.RequiredMode.REQUIRED)
    private String templateContent;

    @Schema(description = "是否禁用（0启用 1禁用）", example = "0", defaultValue = "0", allowableValues = {"0", "1"})
    private Integer disableFlag = 0;
}
