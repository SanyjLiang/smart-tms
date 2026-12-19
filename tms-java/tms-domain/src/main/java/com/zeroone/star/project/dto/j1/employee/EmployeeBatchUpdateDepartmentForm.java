package com.zeroone.star.project.dto.j1.employee;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;
import java.util.List;

/**
 * <p>
 * 描述：批量调整部门表单
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@Schema(description = "批量调整部门表单")
public class EmployeeBatchUpdateDepartmentForm implements Serializable {

    @NotEmpty(message = "员工ID集合不能为空")
    @Size(max = 99, message = "一次最多操作99个员工")
    @Schema(description = "员工ID集合", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<Long> employeeIdList;

    @NotNull(message = "目标部门ID不能为空")
    @Schema(description = "目标部门ID", example = "200",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Long departmentId;
}
