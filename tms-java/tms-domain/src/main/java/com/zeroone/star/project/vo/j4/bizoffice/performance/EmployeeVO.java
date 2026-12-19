package com.zeroone.star.project.vo.j4.bizoffice.performance;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述: 员工选择弹窗行数据
 * </p>
 * <p>版权: &copy;01星球</p>
 * <p>地址: 01星球总部</p>
 * @author xiaojun
 * @version 1.0.0
 */
@Schema(description = "员工选择弹窗行数据")
@Data
public class EmployeeVO {

    private static final long serialVersionUID = 1L;

    /** 员工ID，对应列 employee_id */
    @Schema(description = "员工ID", example = "1")
    private Long employeeId;

    /** 员工姓名，对应列 actual_name */
    @Schema(description = "员工名称", example = "张伟")
    private String actualName;

    /** 部门ID，对应列 department_id */
    @Schema(description = "部门ID", example = "10")
    private Long departmentId;

    /** 部门名称，来自 t_department.name（JOIN 字段） */
    @Schema(description = "部门名称", example = "销售部")
    private String deptName;
}