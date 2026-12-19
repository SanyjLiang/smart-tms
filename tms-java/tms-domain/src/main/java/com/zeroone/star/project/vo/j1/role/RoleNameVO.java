package com.zeroone.star.project.vo.j1.role;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;


@Data
@Schema(description = "角色名称视图显示对象")
public class RoleNameVO {
    @Schema(type = "string", description = "角色ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonSerialize(using = ToStringSerializer.class)
    private Long roleId;

    @Schema(description = "角色名称", example = "销售", requiredMode = Schema.RequiredMode.REQUIRED)
    private String roleName;

    @Schema(description = "角色代码", example = "sales_role", requiredMode = Schema.RequiredMode.REQUIRED)
    private String roleCode;
}
