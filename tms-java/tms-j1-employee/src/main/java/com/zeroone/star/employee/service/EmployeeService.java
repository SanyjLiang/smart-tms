package com.zeroone.star.employee.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.employee.EmployeeAddForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeBatchUpdateDepartmentForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeUpdateForm;
import com.zeroone.star.project.query.j1.employee.EmployeeQuery;
import com.zeroone.star.project.vo.j1.employee.EmployeeVO;

import java.util.List;

public interface EmployeeService {
    /**
     * 通过查询条件获取员工列表
     * @param query 查询条件
     * @return 员工列表
     */
    PageDTO<EmployeeVO> getEmployeePage(EmployeeQuery query);

    /**
     * 根据员工ID获取员工详情
     * @param employeeId 员工ID
     * @return 员工详情
     */
    EmployeeVO getEmployeeDetail(Long employeeId);

    /**
     * 添加员工
     * @param employeeAddForm 员工添加表单
     * @return 员工ID
     */
    String createEmployee(EmployeeAddForm employeeAddForm);

    /**
     * 更新员工
     * @param employeeUpdateForm 员工更新表单
     * @return 员工ID
     */
    String updateEmployee(EmployeeUpdateForm employeeUpdateForm);

    /**
     * 批量删除员工
     * @param employeeIdList 员工ID列表
     * @return 操作结果
     */
    String removeBatchByIds(List<Long> employeeIdList);

    /**
     * 重置员工密码
     * @param employeeId 员工ID
     * @return 操作结果
     */
    String resetPassword(Long employeeId);

    /**
     * 更新员工禁用状态
     * @param employeeId 员工ID
     * @return 操作结果
     */
    String updateDisableStatus(Long employeeId);

    /**
     * 批量更新员工部门
     * @param batchUpdateDepartmentForm 批量更新员工部门表单
     * @return 操作结果
     */
    String updateDepartmentBatch(EmployeeBatchUpdateDepartmentForm batchUpdateDepartmentForm);
}
