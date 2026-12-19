package com.zeroone.star.j1.role.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j1.role.entity.RoleMenu;
import com.zeroone.star.project.vo.j1.menu.MenuDetailVO;

import java.util.List;

/**
 * <p>
 * 角色-菜单 Mapper 接口
 * </p>
 *
 * @author lsj
 * @since 2026-11-18
 */
public interface RoleMenuMapper extends BaseMapper<RoleMenu> {

    List<MenuDetailVO> getAllMenus();

}
