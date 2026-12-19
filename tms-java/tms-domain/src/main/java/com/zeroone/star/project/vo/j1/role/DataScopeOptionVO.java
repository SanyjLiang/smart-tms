package com.zeroone.star.project.vo.j1.role;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;

@Data
@Schema(description = "业务及其可选数据范围")
public class DataScopeOptionVO {
    @Schema(description = "业务项编号")
    private Integer dataScopeType;

    @Schema(description = "业务项名称", example = "运单")
    private String dataScopeTypeName;

    @Schema(description = "该业务的可见范围选项")
    private List<DataScopeViewOptionVO> viewTypeList;
}
