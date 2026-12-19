package com.zeroone.star.project.dto.j1.role;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import java.util.List;

/**
 * 角色分配菜单DTO（支持清空菜单权限）
 */
@Data
@Schema(description = "角色分配菜单权限传输对象")
public class RoleMenuAssignDTO {

    @NotNull(message = "角色id不能为空")
    @Schema(description = "角色ID", example = "5")
    private Long roleId;

    @Schema(description = "分配的菜单ID集合，空集合代表清空该角色菜单权限", example = "[347,136,137]")
    private List<Long> menuIdList;
}
