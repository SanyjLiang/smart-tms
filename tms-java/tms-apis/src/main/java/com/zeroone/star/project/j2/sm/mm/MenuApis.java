package com.zeroone.star.project.j2.sm.mm;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.mm.MenuAddDTO;
import com.zeroone.star.project.dto.j2.sm.mm.MenuModifyDTO;
import com.zeroone.star.project.query.j2.sm.mm.MenuQuery;
import com.zeroone.star.project.vo.j2.sm.mm.MenuDetailVO;
import com.zeroone.star.project.vo.j2.sm.mm.MenuNameTreeVO;
import com.zeroone.star.project.vo.j2.sm.mm.MenuVO;
import com.zeroone.star.project.vo.JsonVO;

import java.util.List;

/**
 * <p>
 * 描述：菜单管理接口
 * @author 回到那时候
 * @version 1.0.0
 */
public interface MenuApis {

    /**
     * 获取菜单名称树
     * <br>
     * 用于父菜单下拉选择与角色分配权限，节点仅包含唯一标识、名称、类型
     * @return 菜单名称树
     */
    JsonVO<List<MenuNameTreeVO>> queryMenuNameTree();

    /**
     * 获取菜单列表（条件 + 分页）
     * @param query 查询条件，含分页参数
     * @return 分页菜单列表
     */
    JsonVO<PageDTO<MenuVO>> queryMenuList(MenuQuery query);

    /**
     * 获取指定菜单详情
     * <br>
     * 用于查看详情和编辑表单回填
     * @param menuId 菜单ID
     * @return 菜单详情
     */
    JsonVO<MenuDetailVO> queryMenuDetail(Long menuId);

    /**
     * 新增菜单
     * @param dto 新增菜单参数
     * @return 新增菜单的ID
     */
    JsonVO<Long> addMenu(MenuAddDTO dto);

    /**
     * PATCH局部修改菜单：未传字段保持原值，明确传null仅允许清空可空字段。
     * @param dto 修改菜单参数，目标菜单ID必传，至少提供一个可编辑字段
     * @return 修改菜单的ID
     */
    JsonVO<Long> modifyMenu(MenuModifyDTO dto);

    /**
     * 无未删除子菜单时，事务内清理角色、员工授权关系并逻辑删除菜单。
     * @param menuId 待删除的菜单ID
     * @return 删除菜单的ID
     */
    JsonVO<Long> removeMenu(Long menuId);
}
