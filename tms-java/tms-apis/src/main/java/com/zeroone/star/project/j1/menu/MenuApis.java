package com.zeroone.star.project.j1.menu;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.menu.MenuAddDTO;
import com.zeroone.star.project.dto.j1.menu.MenuModifyDTO;
import com.zeroone.star.project.query.j1.menu.MenuQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.menu.MenuDetailVO;
import com.zeroone.star.project.vo.j1.menu.MenuListVO;
import com.zeroone.star.project.vo.j1.menu.MenuNameTreeVO;

import java.util.List;

/**
 * <p>
 * 描述：菜单管理接口
 * </p>
 * @author eliauk
 */
public interface MenuApis {
    /**
     * 获取菜单名称树接口
     * @return 菜单名称树森林
     */
    JsonVO<List<MenuNameTreeVO>> queryMenuNameTree();

    /**
     * 获取菜单列表(条件+分页)
     * @param menuQuery 菜单筛选条件和分页参数
     * @return 菜单分页结果，包含当前页的菜单数据和总条数
     */
    JsonVO<PageDTO<MenuListVO>> queryMenuList(MenuQuery menuQuery);

    /**
     * 获取指定菜单详情
     * @param menuId 指定菜单id
     * @return 指定菜单详细数据
     */
    JsonVO<MenuDetailVO> queryMenuDetail(Long menuId);

    /**
     * 添加菜单
     * @param menuAddDTO 添加菜单需要的数据
     * @return 新增成功后的新菜单ID
     */
    JsonVO<String> addMenu(MenuAddDTO menuAddDTO);

    /**
     * 修改菜单
     * @param menuModifyDTO 修改菜单的ID和编辑表单数据
     * @return 修改成功后返回的菜单ID
     */
    JsonVO<String> modifyMenu(MenuModifyDTO menuModifyDTO);

    /**
     * 删除菜单
     * @param menuId 删除菜单的ID
     * @return 删除成功后返回的菜单ID
     */
    JsonVO<String> removeMenu(Long menuId);
}
