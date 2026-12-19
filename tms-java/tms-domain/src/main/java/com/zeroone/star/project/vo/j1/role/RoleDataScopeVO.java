package com.zeroone.star.project.vo.j1.role;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
@Schema(description = "角色已保存的数据范围")
public class RoleDataScopeVO {
    @Schema(description = "业务项编号,匹配可选数据范围中的业务")
    private Integer dataScopeType;

    @Schema(description = "该业务已选的可见范围编码", example = "1")
    private Integer viewType;
}
