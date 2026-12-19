package com.zeroone.star.project.dto.j1.role;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.util.List;

/**
 * 角色员工批量操作数据对象
 *
 * 一. 用于给角色批量添加员工或批量移除员工
 *
 * 二. employeeIds 不能为空
 *
 * @author lsj
 * @since 2026-11-18
 */
@Data
@Schema(description = "角色员工批量操作数据对象")
public class RoleEmployeeBatchDTO {

    @NotNull(message = "角色编号不能为空")
    @Schema(description = "角色编号", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long roleId;

    @NotEmpty(message = "员工编号集合不能为空")
    @Schema(description = "员工编号集合", example = "[101, 102]", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<Long> employeeIds;
}
