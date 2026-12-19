package com.zeroone.star.j1.menu.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.j1.menu.entity.Menu;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.menu.MenuAddDTO;
import com.zeroone.star.project.dto.j1.menu.MenuModifyDTO;
import com.zeroone.star.project.query.j1.menu.MenuQuery;
import com.zeroone.star.project.vo.j1.menu.MenuDetailVO;
import com.zeroone.star.project.vo.j1.menu.MenuListVO;
import com.zeroone.star.project.vo.j1.menu.MenuNameTreeVO;

import java.util.List;

public interface MenuService extends IService<Menu> {

    // 获取菜单名称树
    List<MenuNameTreeVO> queryMenuNameTree();

    // 获取菜单列表（条件 + 分页）
    PageDTO<MenuListVO> queryMenuList(MenuQuery menuQuery);

    // 获取指定菜单详情
    MenuDetailVO queryMenuDetail(Long menuId);

    // 新增菜单
    Long addMenu(MenuAddDTO menuAddDTO);

    // 修改菜单
    Long modifyMenu(MenuModifyDTO menuModifyDTO);

    // 删除菜单
    Long removeMenu(Long menuId);
}
