package com.zeroone.star.sysmanager.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.j2.sm.mm.MenuAddDTO;
import com.zeroone.star.project.dto.j2.sm.mm.MenuModifyDTO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j2.sm.mm.MenuQuery;
import com.zeroone.star.project.vo.j2.sm.mm.MenuVO;
import com.zeroone.star.sysmanager.entity.Menu;
import com.zeroone.star.project.vo.j2.sm.mm.MenuDetailVO;
import com.zeroone.star.project.vo.j2.sm.mm.MenuNameTreeVO;

import java.util.List;

/**
 * <p>
 * 菜单表 服务类
 * </p>
 *
 * @author 回到那时候 xuegong
 * @since 2026-11-24
 */
public interface IMenuService extends IService<Menu> {

    /**
     * 查询指定菜单详情
     *
     * @param menuId 菜单ID
     * @return 菜单详情，不存在返回 null
     */
    MenuDetailVO queryMenuDetail(Long menuId);

    /**
     * 条件分页查询菜单列表
     *
     * @param query 查询条件（含分页参数）
     * @return 分页结果
     */
    PageDTO<MenuVO> queryMenuList(MenuQuery query);

    /**
     * 获取菜单名称树
     * <br>
     * 返回全量菜单（排除已逻辑删除），节点仅含唯一标识、名称、类型，供父菜单下拉与角色权限分配共用
     *
     * @return 树形菜单，无数据返回空列表
     */
    List<MenuNameTreeVO> queryMenuNameTree();

        /**
         * 校验菜单参数并新增菜单。
         *
         * @param dto 新增菜单参数
         * @return 新增菜单ID
         */
        Long addMenu(MenuAddDTO dto);

        /**
         * 根据实际传入字段局部修改菜单，校验合并后的完整状态。
         *
         * @param dto 修改菜单参数
         * @return 修改菜单ID
         */
        Long modifyMenu(MenuModifyDTO dto);

        /**
         * 无未删除子菜单时，事务内清理目标菜单授权关系并逻辑删除。
         *
         * @param menuId 待删除的菜单ID
         * @return 删除菜单ID
         */
        Long removeMenu(Long menuId);

}
