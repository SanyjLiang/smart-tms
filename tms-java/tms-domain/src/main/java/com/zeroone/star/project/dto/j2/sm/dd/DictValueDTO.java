package com.zeroone.star.project.dto.j2.sm.dd;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "字典值DTO")
public class DictValueDTO extends DictValueAddDTO{
    @Schema(description = "字典名称id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long dictValueId;
}
