package com.zeroone.star.project.j1.employee;

import com.zeroone.star.project.dto.j1.employee.DepartmentAddForm;
import com.zeroone.star.project.dto.j1.employee.DepartmentUpdateForm;
import com.zeroone.star.project.vo.j1.employee.DepartmentTreeVO;
import com.zeroone.star.project.vo.j1.employee.DepartmentVO;
import com.zeroone.star.project.vo.JsonVO;

import java.util.List;

/**
 * <p>
 * 描述：组织结构-部门管理接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
public interface DepartmentApis {

    /**
     * 获取部门名称树
     * @param departmentName 部门名称
     * @return 部门树
     */
    JsonVO<List<DepartmentTreeVO>> departmentTree(String departmentName);

    /**
     * 获取部门详情
     * @param departmentId 部门ID
     * @return 部门详情
     */
    JsonVO<DepartmentVO> getDepartment(Long departmentId);

    /**
     * 新增部门
     * @param createDTO 新增部门表单
     * @return 操作结果
     */
    JsonVO<String> addDepartment(DepartmentAddForm createDTO);

    /**
     * 修改部门
     * @param updateDTO 修改部门表单
     * @return 操作结果
     */
    JsonVO<String> updateDepartment(DepartmentUpdateForm updateDTO);

    /**
     * 删除部门
     * @param departmentId 部门ID
     * @return 操作结果
     */
    JsonVO<String> deleteDepartment(Long departmentId);
}
