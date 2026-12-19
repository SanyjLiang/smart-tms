package com.zeroone.star.j1.menu.service.impl;

import cn.hutool.core.bean.BeanUtil;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j1.menu.entity.Menu;
import com.zeroone.star.j1.menu.mapper.MenuMapper;
import com.zeroone.star.j1.menu.service.MenuService;
import com.zeroone.star.project.components.cache.PermissionCacheEvictor;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.project.dto.j1.menu.MenuAddDTO;
import com.zeroone.star.project.dto.j1.menu.MenuModifyDTO;
import com.zeroone.star.project.query.j1.menu.MenuQuery;
import com.zeroone.star.project.utils.tree.TreeUtils;
import com.zeroone.star.project.vo.j1.menu.MenuDetailVO;
import com.zeroone.star.project.vo.j1.menu.MenuListVO;
import com.zeroone.star.project.vo.j1.menu.MenuNameTreeVO;
import jakarta.annotation.Resource;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;
import org.springframework.stereotype.Service;

import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;

@Service
public class MenuServiceImpl extends ServiceImpl<MenuMapper, Menu> implements MenuService {

    @Override
    public List<MenuNameTreeVO> queryMenuNameTree() {
        List<Menu> menus = baseMapper.selectList(
                new LambdaQueryWrapper<Menu>()
                        .eq(Menu::getDeletedFlag, 0)
                        .orderByAsc(Menu::getSort, Menu::getMenuId)
        );

        return TreeUtils.listToTree(menus, menu -> {
            // 创建节点
            MenuNameTreeVO node = new MenuNameTreeVO();
            node.setMenuId(menu.getMenuId());
            node.setMenuName(menu.getMenuName());
            node.setMenuType(menu.getMenuType());

            node.setTnId(menu.getMenuId().toString());
            Long parentId = menu.getParentId();
            node.setTnPid(parentId == 0L ? null : parentId.toString());
            return node;
        });
    }

    @Override
    public PageDTO<MenuListVO> queryMenuList(MenuQuery menuQuery) {
        // 拼查询条件
        LambdaQueryWrapper<Menu> wrapper = new LambdaQueryWrapper<Menu>()
                .eq(Menu::getDeletedFlag, 0)
                .like(StringUtils.hasText(menuQuery.getMenuName()),Menu::getMenuName, menuQuery.getMenuName())
                .eq(menuQuery.getMenuType() != null,
                        Menu::getMenuType, menuQuery.getMenuType())
                .eq(menuQuery.getPlatformFlag() != null,
                        Menu::getPlatformFlag, menuQuery.getPlatformFlag())
                .eq(menuQuery.getVisibleFlag() != null,
                        Menu::getVisibleFlag, menuQuery.getVisibleFlag())
                .orderByAsc(Menu::getSort, Menu::getMenuId);

        List<Menu> menus = baseMapper.selectList(wrapper);
        Set<Long> matchedId = menus.stream().map(Menu::getMenuId).collect(Collectors.toSet());

        // 创建菜单树森林
        List<MenuListVO> roots = TreeUtils.listToTree(menus, menu -> {
            // 创建节点
            MenuListVO node = BeanUtil.copyProperties(menu, MenuListVO.class);
            node.setTnId(menu.getMenuId().toString());

            Long parentId = menu.getParentId();
            if(parentId != null && parentId != 0L && matchedId.contains(parentId)){
                node.setTnPid(parentId.toString());
            }
            return node;
        });

        long pageIndex = Math.max(1L, menuQuery.getPageIndex());
        long pageSize = Math.min(Math.max(1L, menuQuery.getPageSize()), 100L);
        Page<MenuListVO> page = new Page<>(pageIndex, pageSize, roots.size());

        if (pageIndex <= page.getPages()) {
            int from = Math.toIntExact((pageIndex - 1) * pageSize);
            int to = Math.min(from + Math.toIntExact(pageSize), roots.size());
            page.setRecords(roots.subList(from, to));
        }

        return PageDTO.create(page);
    }

    @Override
    public MenuDetailVO queryMenuDetail(Long menuId) {
        if (menuId == null) {
            throw new BusinessException("菜单编号不能为空");
        }
        Menu menu = baseMapper.selectOne(new LambdaQueryWrapper<Menu>()
                .eq(Menu::getMenuId, menuId)
                .eq(Menu::getDeletedFlag, 0));

        if(menu == null){
            return null;
        }

        return BeanUtil.copyProperties(menu, MenuDetailVO.class);
    }

    @Resource
    private UserHolder userHolder;

    @Resource
    private PermissionCacheEvictor permissionCacheEvictor;

    @Override
    @Transactional
    public Long addMenu(MenuAddDTO menuAddDTO) {
        if (menuAddDTO == null) {
            throw new BusinessException("菜单信息不能为空");
        }
        Long currentUserId = currentUserId();

        Long parentId = menuAddDTO.getParentId();
        if (parentId == null) {
            throw new BusinessException("父菜单不能为空");
        }
        if (parentId != 0L && findActiveMenuForUpdate(parentId) == null) {
            throw new BusinessException("父菜单不存在");
        }

        Menu menu = BeanUtil.copyProperties(menuAddDTO, Menu.class);
        // 记录当前创建此菜单的用户id
        menu.setCreateUserId(currentUserId);
        menu.setDeletedFlag(0);

        if (baseMapper.insert(menu) != 1) {
            throw new BusinessException("新增菜单失败");
        }
        return menu.getMenuId();
    }

    @Override
    @Transactional
    public Long modifyMenu(MenuModifyDTO menuModifyDTO) {
        if (menuModifyDTO == null) {
            throw new BusinessException("菜单信息不能为空");
        }
        Long currentUserId = currentUserId();

        Long menuId = menuModifyDTO.getMenuId();
        if (menuId == null) {
            throw new BusinessException("菜单编号不能为空");
        }
        if(findActiveMenuForUpdate(menuId) == null){
            throw new BusinessException("菜单不存在");
        }

        Long parentId = menuModifyDTO.getParentId();
        if (parentId == null) {
            throw new BusinessException("父菜单不能为空");
        }
        Set<Long> visited = new HashSet<>(); // 记录检查过的菜单id

        // 菜单不能把自己，和下面的子菜单设成父菜单，否则会循环
        while(parentId != 0L){
            if(menuId.equals(parentId) || !visited.add(parentId)){
                throw new BusinessException("父菜单关系会形成循环");
            }

            Menu parent = findActiveMenuForUpdate(parentId);
            if(parent == null){
                throw new BusinessException("父菜单不存在");
            }
            parentId = parent.getParentId();
        }

        List<Long> affectedEmployeeIds = baseMapper.selectAffectedEmployeeIdsByMenuId(menuId);
        Menu menu = BeanUtil.copyProperties(menuModifyDTO, Menu.class);
        menu.setUpdateUserId(currentUserId);
        if (baseMapper.updateById(menu) != 1) {
            throw new BusinessException("修改菜单失败");
        }
        permissionCacheEvictor.evictAfterCommit(affectedEmployeeIds);
        return menuId;
    }

    @Override
    @Transactional
    public Long removeMenu(Long menuId) {
        if (menuId == null) {
            throw new BusinessException("菜单编号不能为空");
        }
        Long currentUserId = currentUserId();

        if (findActiveMenuForUpdate(menuId) == null) {
            throw new BusinessException("菜单不存在");
        }

        // 查有多少子菜单，删除菜单要保证没有子菜单
        Long childCount = baseMapper.selectCount(new LambdaQueryWrapper<Menu>()
                .eq(Menu::getParentId, menuId)
                .eq(Menu::getDeletedFlag, 0));

        if (childCount > 0) {
            throw new BusinessException("请先删除子菜单");
        }

        List<Long> affectedEmployeeIds = baseMapper.selectAffectedEmployeeIdsByMenuId(menuId);
        Menu menu = new Menu();
        menu.setMenuId(menuId);
        menu.setDeletedFlag(1);
        menu.setUpdateUserId(currentUserId);
        if (baseMapper.updateById(menu) != 1) {
            throw new BusinessException("删除菜单失败");
        }
        permissionCacheEvictor.evictAfterCommit(affectedEmployeeIds);
        return menuId;
    }

    private Long currentUserId() {
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser == null || !StringUtils.hasText(currentUser.getId())) {
            throw new BusinessException("请先登录");
        }
        try {
            return Long.valueOf(currentUser.getId());
        } catch (NumberFormatException e) {
            throw new BusinessException("登录用户信息异常，请重新登录");
        }
    }

    private Menu findActiveMenuForUpdate(Long menuId){
        return baseMapper.selectOne(new LambdaQueryWrapper<Menu>()
                .select(Menu::getMenuId, Menu::getParentId)
                .eq(Menu::getMenuId, menuId)
                .eq(Menu::getDeletedFlag, 0)
                .last("FOR UPDATE") // 加行锁
        );
    }
}
