package com.zeroone.star.j1.role.service.impl;

import com.zeroone.star.j1.role.convert.RoleMenuConvert;
import com.zeroone.star.j1.role.entity.Role;
import com.zeroone.star.j1.role.entity.RoleMenu;
import com.zeroone.star.j1.role.mapper.RoleEmployeeMapper;
import com.zeroone.star.j1.role.mapper.RoleMapper;
import com.zeroone.star.j1.role.mapper.RoleMenuMapper;
import com.zeroone.star.j1.role.service.IRoleMenuService;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.cache.PermissionCacheEvictor;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.project.dto.j1.role.RoleMenuAssignDTO;
import com.zeroone.star.project.vo.j1.menu.MenuDetailVO;
import com.zeroone.star.project.vo.j1.role.RoleMenuTreeVO;
import com.zeroone.star.project.vo.j1.role.RoleMenuVO;
import jakarta.annotation.Resource;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.*;
import java.util.stream.Collectors;

/**
 * <p>
 * 角色-菜单 服务实现类
 * </p>
 *
 * @author lsj
 * @since 2026-11-18
 */
@Service
@RequiredArgsConstructor
public class RoleMenuServiceImpl extends ServiceImpl<RoleMenuMapper, RoleMenu> implements IRoleMenuService {

    private final RoleMapper roleMapper;
    private final RoleMenuConvert roleMenuConvert;

    @Resource
    private UserHolder userHolder;

    @Resource
    private RoleEmployeeMapper roleEmployeeMapper;

    @Resource
    private PermissionCacheEvictor permissionCacheEvictor;

    @Override
    public RoleMenuVO getMenuTree(Long roleId) {
        if (roleId == null){
            throw new BusinessException("角色编号不能为空");
        }
        Long enterpriseId = currentEnterpriseId();
        requireRole(roleId, enterpriseId);
        boolean includePlatformMenus = isPlatformEnterprise(enterpriseId);
        /* ---------- 1. 查询该角色已勾选的菜单 id ---------- */
        // 用 baseMapper.selectList 而不是 lambdaQuery 链式包装：链式包装需要 MyBatis 代理对象，
        // 单元测试里没法构造；两者生成的 SQL 完全一致。
        List<RoleMenu> roleMenus = baseMapper.selectList(
                Wrappers.<RoleMenu>lambdaQuery()
                        .select(RoleMenu::getMenuId)
                        .eq(RoleMenu::getRoleId, roleId));
        List<Long> selectedMenuIdList = roleMenus.stream()
                .map(RoleMenu::getMenuId)
                .toList();

        RoleMenuVO roleMenuVO = new RoleMenuVO();
        roleMenuVO.setRoleId(roleId);
        roleMenuVO.setSelectedMenuId(selectedMenuIdList);
        List<MenuDetailVO> menus = filterAssignableMenus(baseMapper.getAllMenus(), includePlatformMenus);

        // 第一遍：全部节点都建成 VO，同时建 menuId → VO 索引
        Map<Long, RoleMenuTreeVO> nodeMap = menus.stream()
                .collect(Collectors.toMap(
                        MenuDetailVO::getMenuId,
                        m -> {
                            RoleMenuTreeVO vo = roleMenuConvert.menuDetailVOTORoleMenuTreeVO(m);
                            vo.setChildren(new ArrayList<>());   // 先给空集合，避免 null
                            return vo;
                        },
                        (a, b) -> a,
                        LinkedHashMap::new));

        // 第二遍：挂父子。此时所有节点都已存在，不用管谁先谁后
        menus.forEach(m -> {
            Long pid = m.getParentId();
            if (pid == null || pid == 0L) {
                return;                                  // 根节点没有父
            }
            RoleMenuTreeVO parent = nodeMap.get(pid);
            RoleMenuTreeVO self = nodeMap.get(m.getMenuId());
            if (parent != null) {
                parent.getChildren().add(self);          // 父不存在就跳过，不抛异常
            }
        });

        // 取根，保持 sort 顺序（XML 里 ORDER BY parent_id, sort 已保证）
        List<RoleMenuTreeVO> tree = menus.stream()
                .filter(m -> m.getParentId() == null || m.getParentId() == 0L)
                .map(m -> nodeMap.get(m.getMenuId()))
                .toList();

        roleMenuVO.setMenuTreeList(tree);
        return roleMenuVO;
    }

    @Transactional(rollbackFor = Exception.class)
    @Override
    public Void saveRoleMenu(RoleMenuAssignDTO roleMenuAssignDTO) {
        if (roleMenuAssignDTO == null) {
            throw new BusinessException("角色菜单信息不能为空");
        }
        Long roleId = roleMenuAssignDTO.getRoleId();
        List<Long> menuIdList = roleMenuAssignDTO.getMenuIdList();
        if (roleId == null) {
            throw new BusinessException("角色编号不能为空");
        }
        if (menuIdList == null) {
            throw new BusinessException("菜单编号集合不能为空");
        }
        Long enterpriseId = currentEnterpriseId();
        requireRole(roleId, enterpriseId);
        boolean includePlatformMenus = isPlatformEnterprise(enterpriseId);

        List<Long> distinctMenuIds = menuIdList.stream()
                .filter(Objects::nonNull)
                .distinct()
                .toList();
        if (!distinctMenuIds.isEmpty()) {
            Set<Long> validMenuIds = filterAssignableMenus(
                            baseMapper.getAllMenus(), includePlatformMenus).stream()
                    .map(MenuDetailVO::getMenuId)
                    .collect(Collectors.toSet());
            if (!validMenuIds.containsAll(distinctMenuIds)) {
                throw new BusinessException("存在无效菜单");
            }
        }

        List<Long> affectedEmployeeIds =
                roleEmployeeMapper.selectAffectedEmployeeIdsByRoleId(roleId, enterpriseId);
        // 覆盖保存：先清掉该角色原有的授权关系
        baseMapper.delete(Wrappers.<RoleMenu>lambdaQuery()
                .eq(RoleMenu::getRoleId, roleId));
        if (distinctMenuIds.isEmpty()){
            permissionCacheEvictor.evictAfterCommit(affectedEmployeeIds);
            return null;
        }
        List<RoleMenu> roleMenus = new ArrayList<>();
        for (Long menuId : distinctMenuIds) {
            RoleMenu roleMenu = new RoleMenu();
            roleMenu.setRoleId(roleId);
            roleMenu.setMenuId(menuId);
            roleMenus.add(roleMenu);
        }
        boolean isSaveBatchSuccess = saveBatch(roleMenus);
        if (!isSaveBatchSuccess){
            throw new BusinessException("保存角色菜单关系失败");
        }
        permissionCacheEvictor.evictAfterCommit(affectedEmployeeIds);
        return null;
    }

    private Role requireRole(Long roleId, Long enterpriseId) {
        Role role = roleMapper.selectById(roleId);
        if (role == null || !enterpriseId.equals(role.getEnterpriseId())) {
            throw new BusinessException("角色不存在");
        }
        return role;
    }

    private boolean isPlatformEnterprise(Long enterpriseId) {
        return Integer.valueOf(1).equals(roleMapper.selectPlatformFlagByEnterpriseId(enterpriseId));
    }

    private List<MenuDetailVO> filterAssignableMenus(List<MenuDetailVO> menus, boolean includePlatformMenus) {
        if (menus == null || menus.isEmpty()) {
            return List.of();
        }
        if (includePlatformMenus) {
            return menus;
        }
        return menus.stream()
                .filter(menu -> !Integer.valueOf(1).equals(menu.getPlatformFlag()))
                .toList();
    }

    private Long currentEnterpriseId() {
        Long enterpriseId = userHolder.getCurrentEnterpriseId();
        if (enterpriseId == null) {
            throw new BusinessException("未获取到当前登录企业信息，请重新登录");
        }
        return enterpriseId;
    }
}
