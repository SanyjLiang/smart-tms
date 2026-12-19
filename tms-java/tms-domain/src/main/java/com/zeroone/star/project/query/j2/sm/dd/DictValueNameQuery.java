package com.zeroone.star.project.query.j2.sm.dd;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
public class DictValueNameQuery {

    @Schema(description = "字典编码", example = "", requiredMode = Schema.RequiredMode.REQUIRED)
    private String keyCode;
}
