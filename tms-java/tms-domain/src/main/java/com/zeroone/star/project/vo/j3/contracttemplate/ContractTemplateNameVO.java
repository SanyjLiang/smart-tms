package com.zeroone.star.project.vo.j3.contracttemplate;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述：合同模板名称显示对象，供下游下拉选择使用
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @since 2026-11-23
 */
@Data
@Schema(description = "合同模板名称显示对象")
public class ContractTemplateNameVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "模板ID", example = "1")
    private Long templateId;

    @Schema(description = "模板名称", example = "标准出口运输合同")
    private String templateName;
}
