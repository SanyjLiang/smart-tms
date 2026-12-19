package com.zeroone.star.j1.role.controller;

import com.zeroone.star.j1.role.service.IRoleMenuService;
import com.zeroone.star.project.dto.j1.role.RoleMenuAssignDTO;
import com.zeroone.star.project.j1.role.RoleMenuApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.role.RoleMenuVO;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

/**
 * 企业办公-角色管理-菜单权限前端控制器。
 *
 * @author lsj
 * @since 2026-11-18
 */
@RestController
public class RoleMenuController implements RoleMenuApis {

    @Resource
    private IRoleMenuService roleMenuService;

    @Override
    public JsonVO<RoleMenuVO> getMenuTree(@PathVariable Long roleId) {
        return JsonVO.success(roleMenuService.getMenuTree(roleId));
    }

    @Override
    public JsonVO<Void> saveRoleMenu(@Valid @RequestBody RoleMenuAssignDTO roleMenuAssignDTO) {
        return JsonVO.success(roleMenuService.saveRoleMenu(roleMenuAssignDTO));
    }
}
