package com.zeroone.star.project.dto.j1.employee;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.ToString;

/**
 * <p>
 * 描述：修改部门表单
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * <p>说明：parentId 在本接口中必须传值（业务校验：父级部门id不能为空）</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@ToString(callSuper = true)
@Schema(description = "修改部门表单")
public class DepartmentUpdateForm extends DepartmentAddForm {

    @NotNull(message = "部门ID不能为空")
    @Schema(description = "部门ID", example = "100",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Long departmentId;
}
