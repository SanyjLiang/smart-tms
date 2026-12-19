package com.zeroone.star.project.dto.j1.employee;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述：新增部门表单
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@Schema(description = "新增部门表单")
public class DepartmentAddForm implements Serializable {

    @NotBlank(message = "部门名称不能为空")
    @Size(max = 50, message = "部门名称长度不能超过50")
    @Schema(description = "部门名称", example = "调度部",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String name;

    @NotNull(message = "排序不能为空")
    @Schema(description = "排序", example = "1",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer sort;

    @Schema(description = "部门负责人ID", example = "10001")
    private Long managerId;

    @Schema(description = "上级部门ID；新增时顶级部门可不传，修改时不能为空", example = "0")
    private Long parentId;

    // 企业ID，由后端自动获取，前端不传
    // private Long enterpriseId;
}
