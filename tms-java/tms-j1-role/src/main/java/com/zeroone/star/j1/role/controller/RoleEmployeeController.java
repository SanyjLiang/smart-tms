package com.zeroone.star.j1.role.controller;

import com.zeroone.star.j1.role.service.IRoleEmployeeService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.role.RoleEmployeeBatchDTO;
import com.zeroone.star.project.j1.role.RoleEmployeeApis;
import com.zeroone.star.project.query.j1.role.RoleEmployeeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.role.RoleEmployeeVO;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

/**
 * 企业办公-角色管理-员工前端控制器。
 *
 * @author lsj
 * @since 2026-11-18
 */
@Validated
@RestController
public class RoleEmployeeController implements RoleEmployeeApis {

    @Resource
    private IRoleEmployeeService roleEmployeeService;

    @Override
    public JsonVO<PageDTO<RoleEmployeeVO>> queryRoleEmployees(RoleEmployeeQuery query) {
        return JsonVO.success(roleEmployeeService.queryRoleEmployees(query));
    }

    @Override
    public JsonVO<String> addRoleEmployees(@Valid @RequestBody RoleEmployeeBatchDTO dto) {
        roleEmployeeService.addRoleEmployees(dto);
        return JsonVO.success("添加成功");
    }

    @Override
    public JsonVO<String> removeRoleEmployees(@Valid @RequestBody RoleEmployeeBatchDTO dto) {
        roleEmployeeService.removeRoleEmployees(dto);
        return JsonVO.success("移除成功");
    }
}
