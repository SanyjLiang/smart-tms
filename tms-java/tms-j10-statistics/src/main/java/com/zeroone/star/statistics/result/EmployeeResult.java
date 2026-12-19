package com.zeroone.star.statistics.result;

import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>描述：客服日报-员工信息结果（连表 t_employee + t_department）</p>
 * <p>连表查询结果，不属于单表，故放本模块 result 包。</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Data
public class EmployeeResult {

    /** 员工ID，t_employee.employee_id */
    private Long employeeId;

    /** 员工姓名，t_employee.actual_name */
    private String actualName;

    /** 部门ID，t_employee.department_id */
    private Long departmentId;

    /** 部门名称，t_department.name */
    private String departmentName;

    /** 部门负责人ID，t_department.manager_id */
    private Long managerId;

    /** 部门负责人姓名，关联 t_employee.actual_name */
    private String managerName;
}
