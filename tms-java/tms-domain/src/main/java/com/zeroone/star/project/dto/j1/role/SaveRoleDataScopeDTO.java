package com.zeroone.star.project.dto.j1.role;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.util.List;

@Data
@Schema(description = "保存角色数据范围的请求")
public class SaveRoleDataScopeDTO {
    @NotNull
    @Schema(description = "要设置的角色ID", example = "1001")
    private Long roleId;

    @NotNull
    @Valid
    @Schema(description = "各项业务新选的可见范围")
    private List<ScopeItem> dataScopeItemList;

    @Data
    public static class ScopeItem {
        @NotNull
        @Schema(description = "业务项编号")
        private Integer dataScopeType;

        @NotNull
        @Schema(description = "选的可见范围编码", example = "1")
        private Integer viewType;
    }
}
