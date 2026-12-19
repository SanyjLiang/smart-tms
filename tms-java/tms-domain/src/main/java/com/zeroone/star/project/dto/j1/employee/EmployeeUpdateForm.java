package com.zeroone.star.project.dto.j1.employee;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.ToString;

/**
 * <p>
 * 描述：修改员工表单
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@ToString(callSuper = true)
@Schema(description = "修改员工表单")
public class EmployeeUpdateForm extends EmployeeAddForm {

    @NotNull(message = "员工ID不能为空")
    @Schema(description = "员工ID", example = "10001",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Long employeeId;
}
