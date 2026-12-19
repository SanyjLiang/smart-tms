package com.zeroone.star.project.j1.role;

import com.zeroone.star.project.dto.j1.role.RoleAddDTO;
import com.zeroone.star.project.dto.j1.role.RoleUpdateDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.role.RoleNameVO;
import com.zeroone.star.project.vo.j1.role.RoleVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.*;

import java.util.List;

/**
 * 企业办公-角色管理接口。
 *
 * @author j1-Marry.N
 * @since 2026-11-18
 */
@Tag(name = "企业办公-角色管理", description = "角色名称、角色列表和新增角色接口")
@RequestMapping("/management")
public interface RoleApis {

    @Operation(summary = "获取角色名称列表", description = "获取未删除角色的编号和显示名称，用于角色选择组件")
    @GetMapping("/names")
    JsonVO<List<RoleNameVO>> listRoleNames();

    @Operation(summary = "获取角色列表", description = "获取当前企业下的角色列表")
    @GetMapping
    JsonVO<List<RoleVO>> listRoles();

    @Operation(summary = "新增角色", description = "新增当前企业下的角色")
    @PostMapping
    JsonVO<Void> addRole(@Valid @RequestBody RoleAddDTO roleAddDTO);

    @Operation(summary = "修改角色", description = "修改当前企业下指定角色的信息")
    @PutMapping
    JsonVO<Void> updateRole(@Valid @RequestBody RoleUpdateDTO roleUpdateDTO);

    @Operation(summary = "删除角色", description = "按角色编号删除角色，系统内置角色不可删除")
    @DeleteMapping("/{roleId}")
    JsonVO<Void> deleteRole(@PathVariable Long roleId);

}
