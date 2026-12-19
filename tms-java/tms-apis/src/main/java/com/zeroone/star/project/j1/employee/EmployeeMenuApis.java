package com.zeroone.star.project.j1.employee;

import com.zeroone.star.project.dto.j1.employee.EmployeeMenuUpdateForm;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.employee.EmployeeMenuTreeVO;

/**
 * <p>
 * 描述：企业办公-组织结构-员工权限接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
public interface EmployeeMenuApis {

    /**
     * 获取员工权限。
     *
     * <p>员工设置了个人菜单权限时返回个人权限；未设置时返回其角色默认权限。</p>
     *
     * @param employeeId 员工ID
     * @return 员工有效权限树
     */
    JsonVO<EmployeeMenuTreeVO> getEmployeePermissions(Long employeeId);

    /**
     * 设置员工个人菜单权限。
     *
     * @param updateDTO 员工权限更新表单
     * @return 操作结果
     */
    JsonVO<String> updateEmployeePermissions(EmployeeMenuUpdateForm updateDTO);
}
