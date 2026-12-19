package com.zeroone.star.project.query.j2.sm.dd;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
public class DictValueQuery extends PageQuery {
    @Schema(description = "字典类型", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long dictKeyId;

    @Schema(description = "字典类型名称", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private String keyName;
}
