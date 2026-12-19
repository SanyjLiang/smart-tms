package com.zeroone.star.project.dto.j2.sm.dd;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "字典值添加DTO")
public class DictValueAddDTO {
//    @Schema(description = "字典名称id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
//    private Long dictValueId;

    @Schema(description = "字典类型id",example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long dictKeyId;

    @Schema(description = "编码", example = "Q10", requiredMode = Schema.RequiredMode.REQUIRED)
    private String valueCode;

    @Schema(description = "字典名称", example = "重型牵引车", requiredMode = Schema.RequiredMode.REQUIRED)
    private String valueName;

    @Schema(description = "备注", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String remark;

    @Schema(description = "排序", defaultValue = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer sort;
}
