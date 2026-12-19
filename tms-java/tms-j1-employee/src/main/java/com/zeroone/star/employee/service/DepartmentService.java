package com.zeroone.star.employee.service;

import com.zeroone.star.project.dto.j1.employee.DepartmentAddForm;
import com.zeroone.star.project.dto.j1.employee.DepartmentUpdateForm;
import com.zeroone.star.project.vo.j1.employee.DepartmentTreeVO;
import com.zeroone.star.project.vo.j1.employee.DepartmentVO;

import java.util.List;

public interface DepartmentService {

    /**
     * 获取部门树
     * @return 部门树
     */
    List<DepartmentTreeVO> getDepartmentTree(String departmentName);

    /**
     * 根据部门ID获取部门信息
     * @param departmentId 部门ID
     * @return 部门信息
     */
    DepartmentVO getDepartmentById(Long departmentId);

    /**
     * 创建部门
     * @param createDTO 部门信息
     * @return 创建结果
     */
    String createDepartment(DepartmentAddForm createDTO);

    /**
     * 更新部门
     * @param updateDTO 部门信息
     * @return 更新结果
     */
    String updateDepartment(DepartmentUpdateForm updateDTO);

    /**
     * 删除部门
     * @param departmentId 部门ID
     * @return 删除结果
     */
    String deleteDepartment(Long departmentId);
}
