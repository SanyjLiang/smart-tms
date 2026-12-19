package com.zeroone.star.j1.role.controller;

import com.zeroone.star.j1.role.service.IRoleService;
import com.zeroone.star.project.dto.j1.role.RoleAddDTO;
import com.zeroone.star.project.dto.j1.role.RoleUpdateDTO;
import com.zeroone.star.project.j1.role.RoleApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.role.RoleNameVO;
import com.zeroone.star.project.vo.j1.role.RoleVO;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * 企业办公-角色管理前端控制器。
 *
 * @author lsj
 * @since 2026-11-18
 */
@RestController
public class RoleController implements RoleApis {

    @Resource
    private IRoleService roleService;

    @Override
    public JsonVO<List<RoleNameVO>> listRoleNames() {
        return JsonVO.success(roleService.listRoleNames());
    }

    @Override
    public JsonVO<List<RoleVO>> listRoles() {
        return JsonVO.success(roleService.listRoles());
    }

    @Override
    public JsonVO<Void> addRole(@Valid @RequestBody RoleAddDTO roleAddDTO) {
        return JsonVO.success(roleService.addRole(roleAddDTO));
    }

    @Override
    public JsonVO<Void> updateRole(@Valid @RequestBody RoleUpdateDTO roleUpdateDTO) {
        return JsonVO.success(roleService.updateRole(roleUpdateDTO));
    }

    @Override
    public JsonVO<Void> deleteRole(@PathVariable Long roleId) {
        return JsonVO.success(roleService.deleteRole(roleId));
    }
}
