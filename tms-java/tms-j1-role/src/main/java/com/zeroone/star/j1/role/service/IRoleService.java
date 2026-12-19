package com.zeroone.star.j1.role.service;

import com.zeroone.star.j1.role.entity.Role;
import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.j1.role.RoleAddDTO;
import com.zeroone.star.project.dto.j1.role.RoleUpdateDTO;
import com.zeroone.star.project.vo.j1.role.RoleNameVO;
import com.zeroone.star.project.vo.j1.role.RoleVO;

import java.util.List;

/**
 * <p>
 * 角色表 服务类
 * </p>
 *
 * @author lsj
 * @since 2026-11-18
 */
public interface IRoleService extends IService<Role> {
    List<RoleNameVO> listRoleNames();

    List<RoleVO> listRoles();

    Void addRole(RoleAddDTO roleAddDTO);

    Void updateRole(RoleUpdateDTO roleUpdateDTO);

    Void deleteRole(Long roleId);
}
