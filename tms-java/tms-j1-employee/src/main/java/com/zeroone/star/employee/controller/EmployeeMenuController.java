package com.zeroone.star.employee.controller;

import com.zeroone.star.employee.service.EmployeeMenuService;
import com.zeroone.star.project.dto.j1.employee.EmployeeMenuUpdateForm;
import com.zeroone.star.project.j1.employee.EmployeeMenuApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.employee.EmployeeMenuTreeVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：企业办公-组织结构-员工权限控制器，负责与前端联调
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@RestController
@RequestMapping("/employee-permissions")
@Tag(name = "企业办公-组织结构-员工权限", description = "员工个人定制菜单权限的获取与设置接口")
public class EmployeeMenuController implements EmployeeMenuApis {

    @Autowired
    EmployeeMenuService employeeMenuService;

    @Operation(summary = "获取权限",
            description = "返回员工有效菜单权限和完整菜单树。员工存在个人定制权限时返回个人权限，"
                    + "未设置时返回所属角色默认权限。权限：登录即可")
    @GetMapping("/{employeeId}")
    @Override
    public JsonVO<EmployeeMenuTreeVO> getEmployeePermissions(
            @Parameter(description = "员工ID", required = true, example = "10001")
            @PathVariable("employeeId") Long employeeId) {
        return JsonVO.success(employeeMenuService.getEmployeePermissions(employeeId));
    }

    @Operation(summary = "设置权限",
            description = "保存员工个人定制化菜单权限：先删除该员工原有 t_employee_menu 记录，再批量插入新的菜单ID。"
                    + "权限标识：system:employee:menu:update")
    @PutMapping
    @Override
    public JsonVO<String> updateEmployeePermissions(@Valid @RequestBody EmployeeMenuUpdateForm updateDTO) {
        return JsonVO.success(employeeMenuService.updateEmployeePermissions(updateDTO));
    }
}
