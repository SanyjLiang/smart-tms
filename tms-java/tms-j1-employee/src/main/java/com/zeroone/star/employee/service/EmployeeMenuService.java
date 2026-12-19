package com.zeroone.star.employee.service;

import com.zeroone.star.project.dto.j1.employee.EmployeeMenuUpdateForm;
import com.zeroone.star.project.vo.j1.employee.EmployeeMenuTreeVO;

public interface EmployeeMenuService {

    /**
     * 根据员工ID获取员工权限树
     * @param employeeId 员工ID
     * @return 员工权限树
     */
    EmployeeMenuTreeVO getEmployeePermissions(Long employeeId);

    /**
     * 更新员工权限
     * @param updateDTO 更新权限表单
     * @return 操作结果
     */
    String updateEmployeePermissions(EmployeeMenuUpdateForm updateDTO);
}
