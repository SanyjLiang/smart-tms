package com.zeroone.star.project.vo.j1.role;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "数据可见范围选项")
public class DataScopeViewOptionVO {
    @Schema(description = "可见范围编码",example = "1")
    private Integer viewType;

    @Schema(description = "可见范围名称",example = "本部门")
    private String viewTypeName;
}
