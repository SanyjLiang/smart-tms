package com.zeroone.star.j1.role.controller;

import com.zeroone.star.j1.role.service.IRoleDataScopeService;
import com.zeroone.star.project.dto.j1.role.SaveRoleDataScopeDTO;
import com.zeroone.star.project.j1.role.RoleDataScopeApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.role.DataScopeOptionVO;
import com.zeroone.star.project.vo.j1.role.RoleDataScopeVO;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * 企业办公-角色管理-数据范围前端控制器。
 *
 * @author lsj
 * @author aimiu
 * @since 2026-11-18
 */
@RestController
public class RoleDataScopeController implements RoleDataScopeApis {

    @Resource
    private IRoleDataScopeService roleDataScopeService;

    @Override
    public JsonVO<List<DataScopeOptionVO>> getDataScopeOptions() {
        return JsonVO.success(roleDataScopeService.getDataScopeOptions());
    }

    @Override
    public JsonVO<List<RoleDataScopeVO>> getRoleDataScope(@PathVariable Long roleId) {
        return JsonVO.success(roleDataScopeService.getRoleDataScope(roleId));
    }

    @Override
    public JsonVO<String> saveRoleDataScope(@Valid @RequestBody SaveRoleDataScopeDTO dto) {
        return JsonVO.success(roleDataScopeService.saveRoleDataScope(dto));
    }
}
