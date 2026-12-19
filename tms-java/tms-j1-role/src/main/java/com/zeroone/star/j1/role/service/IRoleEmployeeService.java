package com.zeroone.star.j1.role.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.j1.role.entity.RoleEmployee;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.role.RoleEmployeeBatchDTO;
import com.zeroone.star.project.query.j1.role.RoleEmployeeQuery;
import com.zeroone.star.project.vo.j1.role.RoleEmployeeVO;

/**
 * 角色-员工关联表服务接口。
 *
 * @author lsj
 * @since 2026-11-18
 */
public interface IRoleEmployeeService extends IService<RoleEmployee> {

    PageDTO<RoleEmployeeVO> queryRoleEmployees(RoleEmployeeQuery query);

    void addRoleEmployees(RoleEmployeeBatchDTO dto);

    void removeRoleEmployees(RoleEmployeeBatchDTO dto);
}
