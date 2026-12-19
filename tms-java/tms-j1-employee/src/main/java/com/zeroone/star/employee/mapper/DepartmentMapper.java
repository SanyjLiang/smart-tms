package com.zeroone.star.employee.mapper;

import com.zeroone.star.employee.entity.Department;
import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.project.vo.j1.employee.DepartmentTreeVO;
import com.zeroone.star.project.vo.j1.employee.DepartmentVO;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;

import java.util.List;

/**
* @author 逆光
* @description 针对表【t_department(部门)】的数据库操作Mapper
* @createDate 2026-11-19 18:22:00
* @Entity com.zeroone.star.employee.entity.Department
*/
public interface DepartmentMapper extends BaseMapper<Department> {

    /**
     * 查询指定企业下的全部部门，并关联部门负责人姓名
     * @param enterpriseId 企业ID
     * @return 部门列表（按排序值升序）
     */
    @Select("""
            SELECT d.department_id AS departmentId,
                   d.name AS name,
                   d.manager_id AS managerId,
                   e.actual_name AS managerName,
                   d.parent_id AS parentId,
                   d.enterprise_id AS enterpriseId,
                   d.sort AS sort
            FROM t_department d
                     LEFT JOIN t_employee e ON e.employee_id = d.manager_id
                         AND e.enterprise_id = d.enterprise_id
                         AND e.deleted_flag = 0
            WHERE d.enterprise_id = #{enterpriseId}
            ORDER BY d.sort ASC, d.department_id ASC
            """)
    List<DepartmentTreeVO> selectDepartmentList(@Param("enterpriseId") Long enterpriseId);

    /**
     * 查询部门详情，并关联部门负责人姓名
     * @param departmentId 部门ID
     * @param enterpriseId 企业ID
     * @return 部门详情，部门不存在或不属于该企业时返回 null
     */
    @Select("""
            SELECT d.department_id AS departmentId,
                   d.name AS name,
                   d.manager_id AS managerId,
                   e.actual_name AS managerName,
                   d.parent_id AS parentId,
                   d.enterprise_id AS enterpriseId,
                   d.sort AS sort
            FROM t_department d
                     LEFT JOIN t_employee e ON e.employee_id = d.manager_id
                         AND e.enterprise_id = d.enterprise_id
                         AND e.deleted_flag = 0
            WHERE d.department_id = #{departmentId}
              AND d.enterprise_id = #{enterpriseId}
            """)
    DepartmentVO selectDepartmentDetail(@Param("departmentId") Long departmentId,
                                        @Param("enterpriseId") Long enterpriseId);

    /**
     * 统计指定部门的直接子部门数量
     * @param departmentId 部门ID
     * @param enterpriseId 企业ID
     * @return 子部门数量
     */
    @Select("""
            SELECT COUNT(1)
            FROM t_department
            WHERE parent_id = #{departmentId}
              AND enterprise_id = #{enterpriseId}
            """)
    long countChildDepartments(@Param("departmentId") Long departmentId,
                               @Param("enterpriseId") Long enterpriseId);

    /**
     * 统计指定部门下未删除的员工数量
     * @param departmentId 部门ID
     * @param enterpriseId 企业ID
     * @return 未删除员工数量
     */
    @Select("""
            SELECT COUNT(1)
            FROM t_employee
            WHERE department_id = #{departmentId}
              AND enterprise_id = #{enterpriseId}
              AND deleted_flag = 0
            """)
    long countUndeletedEmployees(@Param("departmentId") Long departmentId,
                                 @Param("enterpriseId") Long enterpriseId);

    /**
     * 更新部门信息，manager_id 为空时同样会覆盖原值
     * @param department 部门信息
     * @return 受影响行数
     */
    @Update("""
            UPDATE t_department
            SET name        = #{name},
                manager_id  = #{managerId},
                parent_id   = #{parentId},
                sort        = #{sort},
                update_time = #{updateTime}
            WHERE department_id = #{departmentId}
              AND enterprise_id = #{enterpriseId}
            """)
    int updateDepartment(Department department);
}
