package com.zeroone.star.j1.role.service.impl;

import com.zeroone.star.j1.role.convert.RoleMenuConvert;
import com.zeroone.star.j1.role.entity.Role;
import com.zeroone.star.j1.role.entity.RoleMenu;
import com.zeroone.star.j1.role.mapper.RoleMapper;
import com.zeroone.star.j1.role.mapper.RoleMenuMapper;
import com.zeroone.star.j1.role.mapper.RoleEmployeeMapper;
import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.core.conditions.Wrapper;
import com.baomidou.mybatisplus.core.metadata.TableInfoHelper;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.components.cache.PermissionCacheEvictor;
import com.zeroone.star.project.dto.j1.role.RoleMenuAssignDTO;
import com.zeroone.star.project.vo.j1.menu.MenuDetailVO;
import com.zeroone.star.project.vo.j1.role.RoleMenuTreeVO;
import com.zeroone.star.project.vo.j1.role.RoleMenuVO;
import org.apache.ibatis.builder.MapperBuilderAssistant;
import org.junit.jupiter.api.BeforeAll;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.InOrder;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.test.util.ReflectionTestUtils;

import java.util.ArrayList;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.ArgumentMatchers.anyCollection;
import static org.mockito.ArgumentMatchers.anyInt;
import static org.mockito.ArgumentMatchers.anyLong;
import static org.mockito.Mockito.doReturn;
import static org.mockito.Mockito.inOrder;
import static org.mockito.Mockito.lenient;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.spy;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

/**
 * 角色-菜单服务单元测试。
 *
 * @author lsj
 * @since 2026-11-25
 */
@ExtendWith(MockitoExtension.class)
class RoleMenuServiceImplTest {

    @Mock
    private RoleMapper roleMapper;

    @Mock
    private RoleMenuMapper roleMenuMapper;

    @Mock
    private RoleMenuConvert roleMenuConvert;

    @Mock
    private UserHolder userHolder;

    @Mock
    private RoleEmployeeMapper roleEmployeeMapper;

    @Mock
    private PermissionCacheEvictor permissionCacheEvictor;

    private RoleMenuServiceImpl roleMenuService;

    /**
     * lambda 形式的 Wrapper（如 lambdaQuery().eq(RoleMenu::getRoleId, ...)）需要 MyBatis-Plus 的
     * TableInfo 缓存才能把方法引用解析成列名，纯单元测试没有启动 MyBatis，这里手工初始化一次。
     */
    @BeforeAll
    static void initTableInfo() {
        MapperBuilderAssistant assistant = new MapperBuilderAssistant(new MybatisConfiguration(), "");
        assistant.setCurrentNamespace("com.zeroone.star.j1.role.mapper.RoleMenuMapper");
        TableInfoHelper.initTableInfo(assistant, RoleMenu.class);
    }

    @BeforeEach
    void setUp() {
        roleMenuService = spy(new RoleMenuServiceImpl(roleMapper, roleMenuConvert));
        ReflectionTestUtils.setField(roleMenuService, "baseMapper", roleMenuMapper);
        ReflectionTestUtils.setField(roleMenuService, "userHolder", userHolder);
        ReflectionTestUtils.setField(roleMenuService, "roleEmployeeMapper", roleEmployeeMapper);
        ReflectionTestUtils.setField(roleMenuService, "permissionCacheEvictor", permissionCacheEvictor);
        lenient().when(userHolder.getCurrentEnterpriseId()).thenReturn(1L);
    }

    // ---------------------------------------------------------------- 权限树

    @Test
    @DisplayName("权限树：roleId 为 null 抛异常")
    void getMenuTree_roleIdNull() {
        assertThrows(RuntimeException.class, () -> roleMenuService.getMenuTree(null));
        verify(roleMapper, never()).selectById(anyLong());
    }

    @Test
    @DisplayName("权限树：普通企业不可分配平台端菜单")
    void getMenuTree_excludesPlatformMenusForEnterprise() {
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));
        when(roleMapper.selectPlatformFlagByEnterpriseId(1L)).thenReturn(0);
        when(roleMenuMapper.selectList(any())).thenReturn(new ArrayList<>());
        MenuDetailVO platformMenu = buildMenu(900L, 0L, "平台管理", 1);
        platformMenu.setPlatformFlag(1);
        when(roleMenuMapper.getAllMenus()).thenReturn(List.of(platformMenu));

        RoleMenuVO vo = roleMenuService.getMenuTree(5L);

        assertTrue(vo.getMenuTreeList().isEmpty());
    }

    @Test
    @DisplayName("权限树：角色不存在抛异常")
    void getMenuTree_roleNotFound() {
        when(roleMapper.selectById(5L)).thenReturn(null);

        RuntimeException ex = assertThrows(RuntimeException.class, () -> roleMenuService.getMenuTree(5L));
        assertEquals("角色不存在", ex.getMessage());
    }

    @Test
    @DisplayName("权限树：三层菜单能正确挂成树，并回显选中 id")
    void getMenuTree_buildThreeLevelTree() {
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));

        // 角色已勾选 111 和 208
        when(roleMenuMapper.selectList(any())).thenReturn(List.of(
                buildRoleMenu(5L, 111L), buildRoleMenu(5L, 208L)));

        // 111(目录) -> 124(页面) -> 208(按钮)
        when(roleMenuMapper.getAllMenus()).thenReturn(List.of(
                buildMenu(111L, 0L, "车务管理", 1),
                buildMenu(124L, 111L, "车辆管理", 2),
                buildMenu(208L, 124L, "查询", 3)));
        mockConvertCopyField();

        RoleMenuVO vo = roleMenuService.getMenuTree(5L);

        assertEquals(5L, vo.getRoleId());
        assertEquals(List.of(111L, 208L), vo.getSelectedMenuId());

        List<RoleMenuTreeVO> tree = vo.getMenuTreeList();
        assertEquals(1, tree.size());
        RoleMenuTreeVO root = tree.get(0);
        assertEquals(111L, root.getMenuId());
        assertEquals("车务管理", root.getMenuName());

        assertEquals(1, root.getChildren().size());
        RoleMenuTreeVO level2 = root.getChildren().get(0);
        assertEquals(124L, level2.getMenuId());
        assertEquals("车辆管理", level2.getMenuName());

        assertEquals(1, level2.getChildren().size());
        RoleMenuTreeVO level3 = level2.getChildren().get(0);
        assertEquals(208L, level3.getMenuId());
        assertEquals("查询", level3.getMenuName());
        assertTrue(level3.getChildren().isEmpty());
    }

    @Test
    @DisplayName("权限树：多个顶级节点各自成树")
    void getMenuTree_multipleRoots() {
        when(roleMapper.selectById(6L)).thenReturn(buildRole(6L));
        when(roleMenuMapper.selectList(any())).thenReturn(new ArrayList<>());
        when(roleMenuMapper.getAllMenus()).thenReturn(List.of(
                buildMenu(111L, 0L, "车务管理", 1),
                buildMenu(128L, 0L, "企业办公", 1),
                buildMenu(124L, 111L, "车辆管理", 2)));
        mockConvertCopyField();

        RoleMenuVO vo = roleMenuService.getMenuTree(6L);

        assertEquals(2, vo.getMenuTreeList().size());
        assertEquals(111L, vo.getMenuTreeList().get(0).getMenuId());
        assertEquals(128L, vo.getMenuTreeList().get(1).getMenuId());
        assertEquals(1, vo.getMenuTreeList().get(0).getChildren().size());
        assertTrue(vo.getMenuTreeList().get(1).getChildren().isEmpty());
        assertTrue(vo.getSelectedMenuId().isEmpty());
    }

    @Test
    @DisplayName("权限树：没有菜单数据时返回空树，不抛异常")
    void getMenuTree_emptyMenus() {
        when(roleMapper.selectById(7L)).thenReturn(buildRole(7L));
        when(roleMenuMapper.selectList(any())).thenReturn(new ArrayList<>());
        when(roleMenuMapper.getAllMenus()).thenReturn(new ArrayList<>());

        RoleMenuVO vo = roleMenuService.getMenuTree(7L);

        assertNotNull(vo);
        assertTrue(vo.getMenuTreeList().isEmpty());
    }

    // ---------------------------------------------------------------- 保存权限

    @Test
    @DisplayName("保存权限：先删旧关联再批量插入")
    void saveRoleMenu_deleteOldThenInsert() {
        RoleMenuAssignDTO dto = new RoleMenuAssignDTO();
        dto.setRoleId(5L);
        dto.setMenuIdList(List.of(111L, 124L, 208L));

        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));
        when(roleMenuMapper.getAllMenus()).thenReturn(List.of(
                buildMenu(111L, 0L, "车务管理", 1),
                buildMenu(124L, 111L, "车辆管理", 2),
                buildMenu(208L, 124L, "查询", 3)));
        doReturn(true).when(roleMenuService).saveBatch(anyCollection());

        roleMenuService.saveRoleMenu(dto);

        // 顺序必须是：delete -> saveBatch
        InOrder inOrder = inOrder(roleMenuMapper, roleMenuService);
        inOrder.verify(roleMenuMapper).delete(any());
        inOrder.verify(roleMenuService).saveBatch(anyCollection());

        // 删除条件里必须带 role_id，避免误删别的角色的授权
        @SuppressWarnings("unchecked")
        ArgumentCaptor<Wrapper<RoleMenu>> wrapperCaptor = ArgumentCaptor.forClass(Wrapper.class);
        verify(roleMenuMapper).delete(wrapperCaptor.capture());
        assertTrue(wrapperCaptor.getValue().getSqlSegment().contains("role_id"));
    }

    @Test
    @DisplayName("保存权限：批量插入失败抛异常")
    void saveRoleMenu_saveBatchFail() {
        RoleMenuAssignDTO dto = new RoleMenuAssignDTO();
        dto.setRoleId(5L);
        dto.setMenuIdList(List.of(111L));

        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));
        when(roleMenuMapper.getAllMenus()).thenReturn(List.of(buildMenu(111L, 0L, "车务管理", 1)));
        doReturn(false).when(roleMenuService).saveBatch(anyCollection());

        RuntimeException ex = assertThrows(RuntimeException.class, () -> roleMenuService.saveRoleMenu(dto));
        assertEquals("保存角色菜单关系失败", ex.getMessage());
        // 旧关联已经被删掉了，这里说明事务必须回滚
        verify(roleMenuMapper).delete(any());
    }

    @Test
    @DisplayName("保存权限：roleId 为 null 抛异常")
    void saveRoleMenu_roleIdNull() {
        RoleMenuAssignDTO dto = new RoleMenuAssignDTO();
        dto.setMenuIdList(List.of(1L));

        assertThrows(RuntimeException.class, () -> roleMenuService.saveRoleMenu(dto));
        verify(roleMapper, never()).selectById(anyLong());
    }

    @Test
    @DisplayName("保存权限：menuIdList 为 null 抛异常")
    void saveRoleMenu_menuIdListNull() {
        RoleMenuAssignDTO dto = new RoleMenuAssignDTO();
        dto.setRoleId(5L);

        RuntimeException ex = assertThrows(RuntimeException.class, () -> roleMenuService.saveRoleMenu(dto));
        assertEquals("菜单编号集合不能为空", ex.getMessage());
    }

    @Test
    @DisplayName("保存权限：空集合表示清空该角色权限，只删不插")
    void saveRoleMenu_emptyList() {
        RoleMenuAssignDTO dto = new RoleMenuAssignDTO();
        dto.setRoleId(5L);
        dto.setMenuIdList(new ArrayList<>());

        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));

        roleMenuService.saveRoleMenu(dto);

        // 空集合 = 清空权限，必须先确认角色属于当前企业，再执行删除
        verify(roleMapper).selectById(5L);
        verify(roleMenuMapper).delete(any());
        verify(roleMenuService, never()).saveBatch(anyCollection());
        verify(permissionCacheEvictor).evictAfterCommit(List.of());
    }

    @Test
    @DisplayName("保存权限：角色不存在抛异常")
    void saveRoleMenu_roleNotFound() {
        RoleMenuAssignDTO dto = new RoleMenuAssignDTO();
        dto.setRoleId(5L);
        dto.setMenuIdList(List.of(111L));

        when(roleMapper.selectById(5L)).thenReturn(null);

        RuntimeException ex = assertThrows(RuntimeException.class, () -> roleMenuService.saveRoleMenu(dto));
        assertEquals("角色不存在", ex.getMessage());
    }

    @Test
    @DisplayName("保存权限：正常保存，逐条组装 roleId + menuId")
    void saveRoleMenu_success() {
        RoleMenuAssignDTO dto = new RoleMenuAssignDTO();
        dto.setRoleId(5L);
        dto.setMenuIdList(List.of(111L, 124L, 208L));

        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));
        when(roleMenuMapper.getAllMenus()).thenReturn(List.of(
                buildMenu(111L, 0L, "车务管理", 1),
                buildMenu(124L, 111L, "车辆管理", 2),
                buildMenu(208L, 124L, "查询", 3)));

        // saveBatch 走 SqlSession 批量执行，单元测试没有数据源，先打桩成成功
        doReturn(true).when(roleMenuService).saveBatch(anyCollection());

        roleMenuService.saveRoleMenu(dto);

        @SuppressWarnings("unchecked")
        ArgumentCaptor<List<RoleMenu>> captor = ArgumentCaptor.forClass(List.class);
        verify(roleMenuService).saveBatch(captor.capture());

        List<RoleMenu> saved = captor.getValue();
        assertEquals(3, saved.size());
        assertEquals(5L, saved.get(0).getRoleId());
        assertEquals(111L, saved.get(0).getMenuId());
        assertEquals(208L, saved.get(2).getMenuId());
        verify(permissionCacheEvictor).evictAfterCommit(List.of());
    }

    // ---------------------------------------------------------------- 辅助方法

    /** 让 mock 的转换器把 id / 名称等关键字段复制到 VO，便于断言树结构 */
    private void mockConvertCopyField() {
        when(roleMenuConvert.menuDetailVOTORoleMenuTreeVO(any())).thenAnswer(invocation -> {
            MenuDetailVO source = invocation.getArgument(0);
            RoleMenuTreeVO vo = new RoleMenuTreeVO();
            vo.setMenuId(source.getMenuId());
            vo.setParentId(source.getParentId());
            vo.setMenuName(source.getMenuName());
            vo.setMenuType(source.getMenuType());
            vo.setChildren(new ArrayList<>());
            return vo;
        });
    }

    private Role buildRole(Long roleId) {
        Role role = new Role();
        role.setRoleId(roleId);
        role.setRoleName("测试角色");
        role.setSystemFlag((byte) 0);
        role.setEnterpriseId(1L);
        return role;
    }

    private RoleMenu buildRoleMenu(Long roleId, Long menuId) {
        RoleMenu roleMenu = new RoleMenu();
        roleMenu.setRoleId(roleId);
        roleMenu.setMenuId(menuId);
        return roleMenu;
    }

    private MenuDetailVO buildMenu(Long menuId, Long parentId, String menuName, Integer menuType) {
        MenuDetailVO menu = new MenuDetailVO();
        menu.setMenuId(menuId);
        menu.setParentId(parentId);
        menu.setMenuName(menuName);
        menu.setMenuType(menuType);
        return menu;
    }
}
