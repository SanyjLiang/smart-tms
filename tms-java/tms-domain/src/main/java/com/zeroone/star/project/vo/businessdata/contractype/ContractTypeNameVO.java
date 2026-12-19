package com.zeroone.star.project.vo.businessdata.contractype;

import io.swagger.v3.oas.annotations.media.Schema;

/**
 * <p>
 * 描述：合同类型名称VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j6
 * @since 2026-11-17
 */
@Schema(description = "合同类型名称VO")
public class ContractTypeNameVO {
    @Schema(description = "合同类型ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long contractTypeId;
    @Schema(description = "合同类型名称", example = "普通货物运输合同", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contractTypeName;
}
