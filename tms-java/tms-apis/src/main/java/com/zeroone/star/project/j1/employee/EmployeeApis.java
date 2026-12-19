package com.zeroone.star.project.j1.employee;

import com.zeroone.star.project.dto.j1.employee.EmployeeAddForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeBatchUpdateDepartmentForm;
import com.zeroone.star.project.dto.j1.employee.EmployeeUpdateForm;
import com.zeroone.star.project.query.j1.employee.EmployeeQuery;
import com.zeroone.star.project.vo.j1.employee.EmployeeVO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.JsonVO;

import java.util.List;

/**
 * <p>
 * 描述：组织结构-员工管理接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
public interface EmployeeApis {

    /**
     * 获取部门员工列表（条件+分页）
     * @param query 查询条件
     * @return 员工分页数据
     */
    JsonVO<PageDTO<EmployeeVO>> query(EmployeeQuery query);

    /**
     * 获取部门员工详情
     * @param employeeId 员工ID
     * @return 员工详情
     */
    JsonVO<EmployeeVO> getDetail(Long employeeId);

    /**
     * 新增员工
     * @param employeeAddForm 新增员工表单
     * @return 初始密码
     */
    JsonVO<String> addEmployee(EmployeeAddForm employeeAddForm);

    /**
     * 修改员工
     * @param employeeUpdateForm 修改员工表单
     * @return 操作结果
     */
    JsonVO<String> updateEmployee(EmployeeUpdateForm employeeUpdateForm);

    /**
     * 删除员工（支持批量）
     * @param employeeIdList 员工ID字符串集合（雪花ID超过JS安全整数范围，建议用字符串）
     * @return 操作结果
     */
    JsonVO<String> batchUpdateDeleteFlag(List<String> employeeIdList);

    /**
     * 重置密码
     * @param employeeId 员工ID
     * @return 重置后的默认密码
     */
    JsonVO<String> resetPassword(Long employeeId);

    /**
     * 启/禁用员工
     * @param employeeId 员工ID
     * @return 操作结果
     */
    JsonVO<String> updateDisableFlag(Long employeeId);

    /**
     * 调整部门（支持批量）
     * @param batchUpdateDepartmentForm 批量调整部门表单
     * @return 操作结果
     */
    JsonVO<String> batchUpdateDepartment(EmployeeBatchUpdateDepartmentForm batchUpdateDepartmentForm);
}
