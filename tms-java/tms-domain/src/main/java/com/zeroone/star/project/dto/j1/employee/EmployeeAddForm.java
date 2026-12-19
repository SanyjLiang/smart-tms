package com.zeroone.star.project.dto.j1.employee;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Pattern;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;
import java.util.List;

/**
 * <p>
 * 描述：新增员工表单
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Data
@Schema(description = "新增员工表单")
public class EmployeeAddForm implements Serializable {

    @NotBlank(message = "员工姓名不能为空")
    @Size(max = 30, message = "员工姓名长度不能超过30")
    @Schema(description = "员工姓名", example = "张三",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String actualName;

    @NotBlank(message = "登录账号不能为空")
    @Size(max = 30, message = "登录账号长度不能超过30")
    @Schema(description = "登录账号", example = "zhangsan",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String loginName;

    @Min(value = 0, message = "性别只能是0男、1女、2其它")
    @Max(value = 2, message = "性别只能是0男、1女、2其它")
    @Schema(description = "性别：0男、1女、2其它", example = "1")
    private Integer gender;

    @NotNull(message = "部门ID不能为空")
    @Schema(description = "部门ID", example = "100",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Long departmentId;

    @NotNull(message = "是否离职不能为空")
    @Schema(description = "是否离职", example = "false",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Boolean leaveFlag;

    @NotNull(message = "是否禁用不能为空")
    @Schema(description = "是否禁用", example = "false",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Boolean disabledFlag;

    @NotBlank(message = "手机号不能为空")
    @Pattern(regexp = "^1[3-9]\\d{9}$", message = "手机号格式不正确")
    @Schema(description = "手机号", example = "13800000000",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String phone;

    @NotNull(message = "角色ID列表不能为空")
    @Schema(description = "角色ID列表")
    private List<Long> roleIdList;

    // 以下字段由后端自动获取，前端不传
    // private Long updateId;
    // private Long enterpriseId;
}
