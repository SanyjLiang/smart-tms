package com.zeroone.star.project.vo.j1.role;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 角色员工显示对象
 *
 * 数据来源于 t_role_employee 关联 t_employee 查询
 *
 * @author lsj
 * @since 2026-11-18
 */
@Data
@Schema(description = "角色员工显示对象")
public class RoleEmployeeVO {

    @Schema(type = "string", description = "员工编号", example = "101", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonSerialize(using = ToStringSerializer.class)
    private Long employeeId;

    @Schema(description = "员工姓名", example = "张三", requiredMode = Schema.RequiredMode.REQUIRED)
    private String actualName;

    @Schema(description = "部门名称", example = "开发部", requiredMode = Schema.RequiredMode.REQUIRED)
    private String departmentName;

    @Schema(description = "企业名称", example = "零一星科技", requiredMode = Schema.RequiredMode.REQUIRED)
    private String enterpriseName;

    @Schema(description = "登录帐号", example = "zhangsan", requiredMode = Schema.RequiredMode.REQUIRED)
    private String loginName;

    @Schema(description = "手机号码", example = "13800138000")
    private String phone;

    @Schema(type = "string", description = "部门编号", example = "12", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonSerialize(using = ToStringSerializer.class)
    private Long departmentId;

    @Schema(description = "禁用状态", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer disabledFlag;
}
