package com.zeroone.star.project.j1.role;

import com.zeroone.star.project.dto.j1.role.RoleMenuAssignDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.role.RoleMenuVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;

/**
 * 企业办公-角色管理-菜单权限接口。
 *
 * @author j1-Marry.N
 * @since 2026-11-18
 */
@Tag(name = "企业办公-角色管理-菜单权限", description = "角色功能权限的查询和保存接口")
@RequestMapping("/menu-permissions")
public interface RoleMenuApis {

    @Operation(summary = "获取指定角色功能权限", description = "获取指定角色已分配的菜单权限树，用于设置页面回显")
    @GetMapping("/{roleId}")
    JsonVO<RoleMenuVO> getMenuTree(
            @Parameter(description = "角色主键ID", required = true, example = "5")
            @PathVariable Long roleId);

    @Operation(summary = "保存角色功能权限设置", description = "覆盖保存指定角色的菜单权限，空集合表示清空权限")
    @PutMapping
    JsonVO<Void> saveRoleMenu(@Valid @RequestBody RoleMenuAssignDTO roleMenuAssignDTO);
}
