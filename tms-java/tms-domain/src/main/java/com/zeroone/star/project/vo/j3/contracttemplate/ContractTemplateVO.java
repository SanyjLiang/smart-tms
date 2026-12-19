package com.zeroone.star.project.vo.j3.contracttemplate;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：ContractTemplate列表显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "ContractTemplate列表显示对象")
public class ContractTemplateVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "模板ID", example = "1")
    private Long templateId;

    @Schema(description = "模板名称", example = "标准出口运输合同")
    private String templateName;

    @Schema(description = "模板内容", example = "甲方：{{companyName}}；乙方：{{carrierName}}；运输条款……")
    private String templateContent;

    @Schema(description = "是否禁用（0启用 1禁用）", example = "0")
    private Integer disableFlag;

    @Schema(description = "创建人名称", example = "张明")
    private String createUserName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @Schema(description = "创建时间", example = "2026-11-20 10:00:00")
    private LocalDateTime createTime;
}
