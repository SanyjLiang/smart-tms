package com.zeroone.star.project.j1.role;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.role.RoleEmployeeBatchDTO;
import com.zeroone.star.project.query.j1.role.RoleEmployeeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.role.RoleEmployeeVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;

/**
 * 企业办公-角色管理-员工接口。
 *
 * <p>严格对应需求清单中的 3 个接口：列表查询、批量添加、批量移除。</p>
 *
 * @author lsj
 * @since 2026-11-18
 */
@Tag(name = "企业办公-角色管理-员工", description = "角色员工列表的查询以及员工批量添加、移除接口")
@RequestMapping("/employees")
public interface RoleEmployeeApis {

    @Operation(summary = "获取角色员工列表（条件+分页）",
            description = "按角色、员工姓名、登录帐号和手机号筛选并分页返回角色员工数据")
    @GetMapping
    JsonVO<PageDTO<RoleEmployeeVO>> queryRoleEmployees(@Valid RoleEmployeeQuery query);

    @Operation(summary = "添加员工到角色（支持批量）",
            description = "批量写入 t_role_employee，已存在的关联关系会被过滤，保证重复提交不报错")
    @PostMapping
    JsonVO<String> addRoleEmployees(@Valid @RequestBody RoleEmployeeBatchDTO dto);

    @Operation(summary = "移除员工的角色（支持批量）",
            description = "按角色编号和员工编号集合批量删除 t_role_employee 中的关联关系，仅解除角色，不影响员工数据")
    @DeleteMapping
    JsonVO<String> removeRoleEmployees(@Valid @RequestBody RoleEmployeeBatchDTO dto);
}
