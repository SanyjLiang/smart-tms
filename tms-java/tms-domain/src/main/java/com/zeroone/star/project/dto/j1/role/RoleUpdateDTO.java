package com.zeroone.star.project.dto.j1.role;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

@Data
@Schema(description = "角色修改DTO")
public class RoleUpdateDTO {

    @NotNull(message = "角色ID不能为空")
    @Schema(description = "角色ID", example = "xx", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long roleId;

    @NotBlank(message = "角色显示名称不能为空")
    @Size(max = 20, message = "角色显示名称长度不能超过20个字符")
    @Schema(description = "角色名称", example = "财务", requiredMode = Schema.RequiredMode.REQUIRED)
    private String roleName;

    @NotBlank(message = "角色代码不能为空")
    @Size(max = 20, message = "角色代码长度不能超过20个字符")
    @Schema(description = "角色代码", example = "finance", requiredMode = Schema.RequiredMode.REQUIRED)
    private String roleCode;

    @Size(max = 255, message = "角色备注长度不能超过255个字符")
    @Schema(description = "角色备注", example = "财务角色")
    private String remark;

    @Schema(description = "系统角色标志", example = "0")
    private Byte systemFlag;

}
