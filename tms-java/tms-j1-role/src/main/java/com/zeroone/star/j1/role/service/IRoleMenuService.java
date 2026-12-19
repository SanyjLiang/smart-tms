package com.zeroone.star.j1.role.service;

import com.zeroone.star.j1.role.entity.RoleMenu;
import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.j1.role.RoleMenuAssignDTO;
import com.zeroone.star.project.vo.j1.role.RoleMenuVO;

/**
 * <p>
 * 角色-菜单 服务类
 * </p>
 *
 * @author lsj
 * @since 2026-11-18
 */
public interface IRoleMenuService extends IService<RoleMenu> {
    RoleMenuVO getMenuTree(Long roleId);

    Void saveRoleMenu(RoleMenuAssignDTO roleMenuAssignDTO);
}
