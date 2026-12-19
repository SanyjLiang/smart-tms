package com.zeroone.star.project.vo.j2.sm.dd;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Schema(description = "字典值名称VO")
@Data
public class DictValueNameVO {

    @Schema(description = "字典名称id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long dictValueId;

    @Schema(description = "编码", example = "Q10", requiredMode = Schema.RequiredMode.REQUIRED)
    private String valueCode;

    @Schema(description = "字典名称", example = "重型牵引车", requiredMode = Schema.RequiredMode.REQUIRED)
    private String valueName;
}
