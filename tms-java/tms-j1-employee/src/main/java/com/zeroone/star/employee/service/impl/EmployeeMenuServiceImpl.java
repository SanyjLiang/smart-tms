package com.zeroone.star.employee.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.zeroone.star.employee.entity.*;
import com.zeroone.star.employee.mapper.EmployeeMapper;
import com.zeroone.star.employee.mapper.EmployeeMenuMapper;
import com.zeroone.star.employee.mapper.MenuMapper;
import com.zeroone.star.employee.mapper.EnterpriseMapper;
import com.zeroone.star.employee.mapper.RoleEmployeeMapper;
import com.zeroone.star.employee.mapper.RoleMenuMapper;
import com.zeroone.star.employee.service.EmployeeMenuService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.constant.RedisConstant;
import com.zeroone.star.project.dto.j1.employee.EmployeeMenuUpdateForm;
import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.project.vo.j1.employee.EmployeeMenuTreeVO;
import com.zeroone.star.project.vo.j1.employee.MenuSimpleTreeVO;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.data.redis.core.RedisTemplate;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.transaction.support.TransactionSynchronization;
import org.springframework.transaction.support.TransactionSynchronizationManager;
import org.springframework.util.StringUtils;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.Set;
import java.util.stream.Collectors;

@Slf4j
@Service
public class EmployeeMenuServiceImpl implements EmployeeMenuService {

    @Resource
    private EmployeeMapper employeeMapper;

    @Resource
    private EmployeeMenuMapper employeeMenuMapper;

    @Resource
    private RoleEmployeeMapper roleEmployeeMapper;

    @Resource
    private RoleMenuMapper roleMenuMapper;

    @Resource
    private MenuMapper menuMapper;

    @Resource
    private EnterpriseMapper enterpriseMapper;

    @Resource
    private UserHolder userHolder;

    @Resource
    private RedisTemplate<String, Object> redisTemplate;

    @Override
    public EmployeeMenuTreeVO getEmployeePermissions(Long employeeId) {

        // 校验当前登录用户
        UserDTO currentUser = requireCurrentUser();

        Employee employee = requireEmployee(employeeId, currentUser.getEnterpriseId());
        List<Menu> availableMenus = queryAvailableMenus(employee);

        // 获取所有可用菜单的ID集合
        Set<Long> availableMenuIds = availableMenus.stream()
                .map(Menu::getMenuId)
                .filter(Objects::nonNull)
                .collect(Collectors.toCollection(LinkedHashSet::new));

        // 确定最终有效的菜单ID列表
        List<Long> effectiveMenuIds;
        // 如果是管理员，则有效菜单ID列表为所有可用菜单ID列表
        if (Integer.valueOf(1).equals(employee.getAdministratorFlag())) {
            // 管理员
            effectiveMenuIds = new ArrayList<>(availableMenuIds);
        } else {
            // 非管理员：个人权限菜单ID列表为空，则查询该员工所有角色的权限菜单ID列表
            List<Long> personalMenuIds = employeeMenuMapper.selectList(new LambdaQueryWrapper<EmployeeMenu>()
                            .eq(EmployeeMenu::getEmployeeId, employeeId)
                            .orderByAsc(EmployeeMenu::getEmployeeMenuId))
                    .stream()
                    .map(EmployeeMenu::getMenuId)
                    .filter(Objects::nonNull)
                    .distinct()
                    .toList();

            effectiveMenuIds = personalMenuIds.isEmpty()
                    ? queryRoleMenuIds(employeeId)
                    : personalMenuIds;
        }

        // 过滤出有效的菜单ID列表
        List<Long> selectedMenuIds = effectiveMenuIds.stream()
                .filter(availableMenuIds::contains)
                .distinct()
                .toList();

        // 构建结果对象
        EmployeeMenuTreeVO result = new EmployeeMenuTreeVO();
        result.setEmployeeId(employeeId);
        result.setMenuTreeList(buildMenuTree(availableMenus));
        result.setSelectedMenuId(selectedMenuIds);
        return result;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public String updateEmployeePermissions(EmployeeMenuUpdateForm updateDTO) {
        if (updateDTO == null) {
            throw new BusinessException("员工权限信息不能为空");
        }

        // 校验当前登录用户
        UserDTO currentUser = requireCurrentUser();

        // 验证员工ID存在
        Long employeeId = updateDTO.getEmployeeId();
        // 验证员工ID存在
        Employee employee = requireEmployee(employeeId, currentUser.getEnterpriseId());

        // 验证菜单ID列表
        if (updateDTO.getMenuIdList() == null) {
            throw new BusinessException("选中的菜单ID集合不能为空");
        }
        List<Long> menuIdList = updateDTO.getMenuIdList().stream()
                .filter(Objects::nonNull)
                .distinct()
                .toList();

        // 验证菜单ID列表有效
        Set<Long> availableMenuIds = queryAvailableMenus(employee).stream()
                .map(Menu::getMenuId)
                .filter(Objects::nonNull)
                .collect(Collectors.toCollection(LinkedHashSet::new));

        // 验证菜单ID列表有效，即菜单ID列表不能为空，并且列表中的菜单ID必须对应有效的菜单（即菜单ID必须存在且对应菜单的disabledFlag必须为0）
        validateMenuIds(menuIdList, availableMenuIds);

        // 删除该员工所有权限
        employeeMenuMapper.delete(new LambdaQueryWrapper<EmployeeMenu>()
                .eq(EmployeeMenu::getEmployeeId, employeeId));

        // 重新添加该员工权限
        for (Long menuId : menuIdList) {
            EmployeeMenu employeeMenu = new EmployeeMenu();
            employeeMenu.setEmployeeId(employeeId);
            employeeMenu.setMenuId(menuId);
            if (employeeMenuMapper.insert(employeeMenu) != 1) {
                throw new BusinessException("保存员工菜单权限失败");
            }
        }
        evictUserPermissionCacheAfterCommit(employeeId);
        return "员工权限设置成功";
    }

    /**
     * 校验当前登录用户信息是否完整。
     */
    private UserDTO requireCurrentUser() {
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser == null) {
            throw new BusinessException("未获取到当前登录用户，请重新登录");
        }
        if (!Byte.valueOf("1").equals(currentUser.getIsEnabled())) {
            throw new BusinessException("当前登录用户已禁用，请重新登录");
        }
        if (!StringUtils.hasText(currentUser.getId()) || currentUser.getEnterpriseId() == null) {
            throw new BusinessException("当前登录用户信息不完整，请重新登录");
        }
        return currentUser;
    }

    private Employee requireEmployee(Long employeeId, Long enterpriseId) {
        if (employeeId == null) {
            throw new BusinessException("员工ID不能为空");
        }
        Employee employee = employeeMapper.selectOne(new LambdaQueryWrapper<Employee>()
                .eq(Employee::getEmployeeId, employeeId)
                .eq(Employee::getEnterpriseId, enterpriseId));
        if (employee == null) {
            throw new BusinessException("员工不存在或不属于当前企业");
        }
        return employee;
    }



    /**
     * 查询该员工所有角色的权限菜单ID列表
     * @param employeeId 员工ID
     * @return 该员工所有角色的权限菜单ID列表
     */
    private List<Long> queryRoleMenuIds(Long employeeId) {
        List<Long> roleIdList = roleEmployeeMapper.selectList(new LambdaQueryWrapper<RoleEmployee>()
                        .eq(RoleEmployee::getEmployeeId, employeeId))
                .stream()
                .map(RoleEmployee::getRoleId)
                .filter(Objects::nonNull)
                .distinct()
                .toList();
        if (roleIdList.isEmpty()) {
            return List.of();
        }

        return roleMenuMapper.selectList(new LambdaQueryWrapper<RoleMenu>()
                        .in(RoleMenu::getRoleId, roleIdList)
                        .orderByAsc(RoleMenu::getRoleMenuId))
                .stream()
                .map(RoleMenu::getMenuId)
                .filter(Objects::nonNull)
                .distinct()
                .toList();
    }

    /**
     * 查询员工企业可配置的菜单。
     * 平台企业显示平台端和企业端菜单，普通企业只显示企业端菜单。
     */
    private List<Menu> queryAvailableMenus(Employee employee) {
        LambdaQueryWrapper<Menu> queryWrapper = new LambdaQueryWrapper<Menu>()
                .eq(Menu::getDisabledFlag, 0)
                .orderByAsc(Menu::getSort)
                .orderByAsc(Menu::getMenuId);

        Enterprise enterprise = employee.getEnterpriseId() == null
                ? null
                : enterpriseMapper.selectById(employee.getEnterpriseId());
        boolean platformEnterprise = enterprise != null
                && Integer.valueOf(1).equals(enterprise.getPlatformFlag());
        if (!platformEnterprise) {
            queryWrapper.eq(Menu::getPlatformFlag, 0);
        }
        return menuMapper.selectList(queryWrapper);
    }

    /**
     * 校验菜单ID是否都属于当前企业可配置的启用菜单。
     */
    private void validateMenuIds(List<Long> menuIdList, Set<Long> availableMenuIds) {
        if (menuIdList.isEmpty()) {
            return;
        }
        if (!availableMenuIds.containsAll(menuIdList)) {
            throw new BusinessException("存在无效、已禁用或不属于当前企业的菜单");
        }
    }

    /**
     * 构建菜单树
     * @param menuList 菜单列表
     * @return 菜单树
     */
    private List<MenuSimpleTreeVO> buildMenuTree(List<Menu> menuList) {
        if (menuList.isEmpty()) {
            return List.of();
        }

        List<Menu> sortedMenus = new ArrayList<>(menuList);
        sortedMenus.sort(Comparator
                .comparing(Menu::getSort, Comparator.nullsLast(Integer::compareTo))
                .thenComparing(Menu::getMenuId, Comparator.nullsLast(Long::compareTo)));

        Map<Long, MenuSimpleTreeVO> nodeMap = new LinkedHashMap<>();
        for (Menu menu : sortedMenus) {
            MenuSimpleTreeVO node = new MenuSimpleTreeVO();
            node.setMenuId(menu.getMenuId());
            node.setMenuName(menu.getMenuName());
            node.setContextMenuId(menu.getContextMenuId());
            node.setParentId(menu.getParentId());
            node.setMenuType(menu.getMenuType());
            node.setChildren(new ArrayList<>());
            nodeMap.put(menu.getMenuId(), node);
        }

        List<MenuSimpleTreeVO> roots = new ArrayList<>();
        for (Menu menu : sortedMenus) {
            MenuSimpleTreeVO node = nodeMap.get(menu.getMenuId());
            Long effectiveParentId = resolveParentId(menu);
            MenuSimpleTreeVO parent = effectiveParentId == null ? null : nodeMap.get(effectiveParentId);
            if (parent == null) {
                roots.add(node);
            } else {
                parent.getChildren().add(node);
            }
        }
        return roots;
    }

    /**
     * 解析菜单的父ID
     * @param menu 菜单
     * @return 父ID
     */
    private Long resolveParentId(Menu menu) {
        if (Integer.valueOf(3).equals(menu.getMenuType()) && menu.getContextMenuId() != null) {
            return menu.getContextMenuId();
        }
        if (menu.getParentId() == null || menu.getParentId() == 0L) {
            return null;
        }
        return menu.getParentId();
    }

    /**
     * 在事务提交后清理目标员工的权限缓存。
     */
    private void evictUserPermissionCacheAfterCommit(Long employeeId) {
        Runnable eviction = () -> {
            try {
                redisTemplate.delete(RedisConstant.USER_INFO_PREFIX + employeeId);
            } catch (Exception e) {
                log.warn("清理员工权限缓存失败，employeeId={}", employeeId, e);
            }
        };
        if (!TransactionSynchronizationManager.isSynchronizationActive()) {
            eviction.run();
            return;
        }
        TransactionSynchronizationManager.registerSynchronization(new TransactionSynchronization() {
            @Override
            public void afterCommit() {
                eviction.run();
            }
        });
    }
}
