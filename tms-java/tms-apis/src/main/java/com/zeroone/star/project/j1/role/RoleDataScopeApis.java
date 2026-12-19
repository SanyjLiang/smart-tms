package com.zeroone.star.project.j1.role;

import com.zeroone.star.project.dto.j1.role.SaveRoleDataScopeDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.role.DataScopeOptionVO;
import com.zeroone.star.project.vo.j1.role.RoleDataScopeVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;

import java.util.List;

/**
 * 企业办公-角色管理-数据范围接口。
 */
@Tag(name = "企业办公-角色管理-数据范围", description = "角色数据范围的查询和保存接口")
@RequestMapping("/data-scopes")
public interface RoleDataScopeApis {

    @Operation(summary = "获取可选数据范围", description = "获取系统支持配置数据范围的业务，以及每项业务可选的可见范围")
    @GetMapping("/options")
    JsonVO<List<DataScopeOptionVO>> getDataScopeOptions();

    @Operation(summary = "获取指定角色数据范围", description = "获取指定角色已保存的数据范围设置，用于设置页面回显")
    @GetMapping("/{roleId}")
    JsonVO<List<RoleDataScopeVO>> getRoleDataScope(
            @Parameter(description = "角色主键ID", required = true, example = "1001")
            @PathVariable Long roleId);

    @Operation(summary = "保存角色数据范围设置", description = "覆盖保存指定角色的数据范围设置")
    @PutMapping
    JsonVO<String> saveRoleDataScope(@Valid @RequestBody SaveRoleDataScopeDTO dto);
}
