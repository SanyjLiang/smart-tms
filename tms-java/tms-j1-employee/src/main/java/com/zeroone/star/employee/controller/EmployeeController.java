package com.zeroone.star.employee.controller;

import com.zeroone.star.employee.service.EmployeeService;
import com.zeroone.star.project.j1.employee.EmployeeApis;
import com.zeroone.star.project.dto.j1.employee.EmployeeAddForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeBatchUpdateDepartmentForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeUpdateForm;
import com.zeroone.star.project.query.j1.employee.EmployeeQuery;
import com.zeroone.star.project.vo.j1.employee.EmployeeVO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;
import java.util.Objects;

/**
 * <p>
 * 描述：组织结构-员工管理控制器，负责与前端联调
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@RestController
@RequestMapping("/employees")
@Tag(name = "企业办公-组织结构-员工管理", description = "部门员工分页查询、员工详情及员工增删改、密码与状态管理接口")
public class EmployeeController implements EmployeeApis {

    @Autowired
    private EmployeeService employeeService;

    @Operation(summary = "获取部门员工列表（条件+分页）",
            description = "组织架构右侧“部门人员”列表，支持按部门、关键字、在职/离职、禁用/启用筛选。"
                    + "权限标识：system:employee:query")
    @GetMapping("/query")
    @Override
    public JsonVO<PageDTO<EmployeeVO>> query(@Valid EmployeeQuery query) {
        return JsonVO.success(employeeService.getEmployeePage(query));
    }

    @Operation(summary = "获取部门员工详情",
            description = "用于查看/修改员工时回显表单。权限：登录即可")
    @GetMapping("/{employeeId}")
    @Override
    public JsonVO<EmployeeVO> getDetail(
            @Parameter(description = "员工ID", required = true, example = "10001")
            @PathVariable("employeeId") Long employeeId) {
        return JsonVO.success(employeeService.getEmployeeDetail(employeeId));
    }

    @Operation(summary = "新增员工",
            description = "成功后 data 返回初始密码。权限标识：system:employee:add")
    @PostMapping
    @Override
    public JsonVO<String> addEmployee(@Valid @RequestBody EmployeeAddForm employeeAddForm) {
        return JsonVO.success(employeeService.createEmployee(employeeAddForm));
    }

    @Operation(summary = "修改员工",
            description = "传入 roleIdList 时会更新员工角色关联。权限标识：system:employee:update")
    @PutMapping
    @Override
    public JsonVO<String> updateEmployee(@Valid @RequestBody EmployeeUpdateForm employeeUpdateForm) {
        return JsonVO.success(employeeService.updateEmployee(employeeUpdateForm));
    }

    @Operation(summary = "删除员工（支持批量）",
            description = "逻辑删除，更新 t_employee.deleted_flag = true。请求体直接传员工ID数组，"
                    + "例如 [\"10001\",\"10002\"]；雪花ID超过JS安全整数范围，推荐用字符串。"
                    + "权限标识：system:employee:delete")
    @DeleteMapping("/batch")
    @Override
    public JsonVO<String> batchUpdateDeleteFlag(@RequestBody List<String> employeeIdList) {
        List<Long> ids = employeeIdList.stream()
                .filter(Objects::nonNull)
                .map(String::trim)
                .filter(id -> !id.isEmpty())
                .map(Long::valueOf)
                .toList();
        return JsonVO.success(employeeService.removeBatchByIds(ids));
    }

    @Operation(summary = "重置密码",
            description = "将密码重置为默认密码，并把默认密码返回给前端展示。权限标识：system:employee:password:reset")
    @PutMapping("/{employeeId}/password/reset")
    @Override
    public JsonVO<String> resetPassword(
            @Parameter(description = "员工ID", required = true, example = "10001")
            @PathVariable("employeeId") Long employeeId) {
        return JsonVO.success(employeeService.resetPassword(employeeId));
    }

    @Operation(summary = "启/禁用员工",
            description = "切换员工启用/禁用状态。权限标识：system:employee:disabled")
    @PutMapping("/{employeeId}/status")
    @Override
    public JsonVO<String> updateDisableFlag(
            @Parameter(description = "员工ID", required = true, example = "10001")
            @PathVariable("employeeId") Long employeeId) {
        return JsonVO.success(employeeService.updateDisableStatus(employeeId));
    }

    @Operation(summary = "调整部门（支持批量）",
            description = "批量把员工调整到指定部门，一次最多99个员工。权限标识：system:employee:department:update")
    @PutMapping("/batch/department")
    @Override
    public JsonVO<String> batchUpdateDepartment(
            @Valid @RequestBody EmployeeBatchUpdateDepartmentForm batchUpdateDepartmentForm) {
        return JsonVO.success(employeeService.updateDepartmentBatch(batchUpdateDepartmentForm));
    }
}
