package com.zeroone.star.employee.controller;

import com.zeroone.star.employee.service.DepartmentService;
import com.zeroone.star.project.j1.employee.DepartmentApis;
import com.zeroone.star.project.dto.j1.employee.DepartmentAddForm;
import com.zeroone.star.project.dto.j1.employee.DepartmentUpdateForm;
import com.zeroone.star.project.vo.j1.employee.DepartmentTreeVO;
import com.zeroone.star.project.vo.j1.employee.DepartmentVO;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * <p>
 * 描述：组织结构-部门管理控制器，负责与前端联调
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@RestController
@RequestMapping("/departments")
@Tag(name = "企业办公-组织结构-部门管理", description = "部门树查询、部门详情及部门增删改接口")
public class DepartmentController implements DepartmentApis {

    @Resource
    private DepartmentService departmentService;

    @Operation(summary = "获取部门名称树",
            description = "返回当前登录企业下的部门树。导图要求支持按部门名称筛选。权限：登录即可")
    @GetMapping("/tree")
    @Override
    public JsonVO<List<DepartmentTreeVO>> departmentTree(
            @Parameter(description = "部门名称", required = false, example = "运输部")
            @RequestParam(value = "departmentName", required = false) String departmentName) {
        return JsonVO.success(departmentService.getDepartmentTree(departmentName));
    }

    @Operation(summary = "获取部门详情",
            description = "用于查看部门详情或修改表单回显。权限：登录即可")
    @GetMapping("/{departmentId}")
    @Override
    public JsonVO<DepartmentVO> getDepartment(
            @Parameter(description = "部门ID", required = true, example = "100")
            @PathVariable("departmentId") Long departmentId) {
        return JsonVO.success(departmentService.getDepartmentById(departmentId));
    }

    @Operation(summary = "新增部门",
            description = "enterpriseId 由后端从登录凭证中获取，前端不传。权限标识：system:department:add")
    @PostMapping
    @Override
    public JsonVO<String> addDepartment(@Valid @RequestBody DepartmentAddForm createDTO) {
        return JsonVO.success(departmentService.createDepartment(createDTO));
    }

    @Operation(summary = "修改部门",
            description = "业务校验：parentId 不能为空；部门必须存在。权限标识：system:department:update")
    @PutMapping
    @Override
    public JsonVO<String> updateDepartment(@Valid @RequestBody DepartmentUpdateForm updateDTO) {
        return JsonVO.success(departmentService.updateDepartment(updateDTO));
    }

    @Operation(summary = "删除部门",
            description = "业务校验：部门必须存在；不能存在子部门；部门下不能有未删除员工。权限标识：system:department:delete")
    @DeleteMapping("/{departmentId}")
    @Override
    public JsonVO<String> deleteDepartment(
            @Parameter(description = "部门ID", required = true, example = "100")
            @PathVariable("departmentId") Long departmentId) {
        return JsonVO.success(departmentService.deleteDepartment(departmentId));
    }
}
