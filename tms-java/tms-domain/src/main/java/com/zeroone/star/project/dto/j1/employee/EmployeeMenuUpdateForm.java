package com.zeroone.star.project.dto.j1.employee;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.io.Serializable;
import java.util.List;

/**
 * <p>
 * 描述：员工权限更新表单
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@Schema(description = "员工权限更新表单")
public class EmployeeMenuUpdateForm implements Serializable {

    @NotNull(message = "员工ID不能为空")
    @Schema(description = "员工ID", example = "10001",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Long employeeId;

    @NotNull(message = "选中的菜单ID集合不能为空")
    @Schema(description = "选中的菜单ID集合；为空表示清空该员工的定制权限")
    private List<Long> menuIdList;
}
