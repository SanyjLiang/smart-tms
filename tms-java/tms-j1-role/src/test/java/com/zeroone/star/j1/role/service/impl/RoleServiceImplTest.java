package com.zeroone.star.j1.role.service.impl;

import com.baomidou.mybatisplus.core.conditions.Wrapper;
import com.zeroone.star.j1.role.convert.RoleConvert;
import com.zeroone.star.j1.role.entity.Role;
import com.zeroone.star.j1.role.mapper.RoleDataScopeMapper;
import com.zeroone.star.j1.role.mapper.RoleEmployeeMapper;
import com.zeroone.star.j1.role.mapper.RoleMapper;
import com.zeroone.star.j1.role.mapper.RoleMenuMapper;
import com.zeroone.star.project.components.cache.PermissionCacheEvictor;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j1.role.RoleAddDTO;
import com.zeroone.star.project.dto.j1.role.RoleUpdateDTO;
import com.zeroone.star.project.vo.j1.role.RoleNameVO;
import com.zeroone.star.project.vo.j1.role.RoleVO;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.test.util.ReflectionTestUtils;

import java.util.ArrayList;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.ArgumentMatchers.anyLong;
import static org.mockito.Mockito.lenient;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

/**
 * 角色服务单元测试。
 * <p>
 * 纯 Mockito 测试：不启动 Spring 容器、不连接数据库，只验证业务判断逻辑。
 * </p>
 *
 * @author lsj
 * @since 2026-11-25
 */
@ExtendWith(MockitoExtension.class)
class RoleServiceImplTest {

    @Mock
    private RoleMapper roleMapper;

    @Mock
    private RoleConvert roleConvert;

    @Mock
    private RoleEmployeeMapper roleEmployeeMapper;

    @Mock
    private RoleMenuMapper roleMenuMapper;

    @Mock
    private RoleDataScopeMapper roleDataScopeMapper;

    @Mock
    private UserHolder userHolder;

    @Mock
    private PermissionCacheEvictor permissionCacheEvictor;

    private RoleServiceImpl roleService;

    @BeforeEach
    void setUp() {
        // 用真实构造器创建，再手工把 ServiceImpl 的 baseMapper 换成 mock
        roleService = new RoleServiceImpl(roleConvert);
        ReflectionTestUtils.setField(roleService, "baseMapper", roleMapper);
        ReflectionTestUtils.setField(roleService, "userHolder", userHolder);
        ReflectionTestUtils.setField(roleService, "roleEmployeeMapper", roleEmployeeMapper);
        ReflectionTestUtils.setField(roleService, "roleMenuMapper", roleMenuMapper);
        ReflectionTestUtils.setField(roleService, "roleDataScopeMapper", roleDataScopeMapper);
        ReflectionTestUtils.setField(roleService, "permissionCacheEvictor", permissionCacheEvictor);
        lenient().when(userHolder.getCurrentEnterpriseId()).thenReturn(1L);
    }

    // ---------------------------------------------------------------- 查询

    @Test
    @DisplayName("角色名称为空时返回空集合，不调用转换器")
    void listRoleNames_empty() {
        // this.list() -> baseMapper.selectList(...)，mock 默认返回 null
        when(roleMapper.selectList(any())).thenReturn(null);

        List<RoleNameVO> result = roleService.listRoleNames();

        assertTrue(result.isEmpty());
        verify(roleConvert, never()).roleListToRoleNameVOList(any());
    }

    @Test
    @DisplayName("角色名称列表正常转换")
    void listRoleNames_normal() {
        Role role = buildRole(1L, "销售", "sales_role", (byte) 0);
        RoleNameVO vo = new RoleNameVO();
        vo.setRoleId(1L);
        vo.setRoleName("销售");
        vo.setRoleCode("sales_role");

        when(roleMapper.selectList(any())).thenReturn(List.of(role));
        when(roleConvert.roleListToRoleNameVOList(any())).thenReturn(List.of(vo));

        List<RoleNameVO> result = roleService.listRoleNames();

        assertEquals(1, result.size());
        assertEquals("销售", result.get(0).getRoleName());
    }

    @Test
    @DisplayName("角色列表为空时返回空集合")
    void listRoles_empty() {
        when(roleMapper.selectList(any())).thenReturn(new ArrayList<>());

        List<RoleVO> result = roleService.listRoles();

        assertTrue(result.isEmpty());
        verify(roleConvert, never()).roleListToRoleVOList(any());
    }

    @Test
    @DisplayName("角色列表正常转换")
    void listRoles_normal() {
        Role role = buildRole(2L, "财务", "finance", (byte) 0);
        RoleVO vo = new RoleVO();
        vo.setRoleId(2L);
        vo.setRoleName("财务");

        when(roleMapper.selectList(any())).thenReturn(List.of(role));
        when(roleConvert.roleListToRoleVOList(any())).thenReturn(List.of(vo));

        List<RoleVO> result = roleService.listRoles();

        assertEquals(1, result.size());
        assertEquals("财务", result.get(0).getRoleName());
    }

    // ---------------------------------------------------------------- 新增

    @Test
    @DisplayName("新增：DTO 为 null 直接抛异常")
    void addRole_nullDto() {
        assertThrows(RuntimeException.class, () -> roleService.addRole(null));
        verify(roleMapper, never()).insert(any(Role.class));
    }

    @Test
    @DisplayName("新增：保存成功")
    void addRole_success() {
        RoleAddDTO dto = new RoleAddDTO();
        dto.setRoleName("财务");
        dto.setRoleCode("finance");

        Role role = buildRole(null, "财务", "finance", (byte) 0);
        when(roleConvert.roleAddDTOTORole(dto)).thenReturn(role);
        when(roleMapper.insert(any(Role.class))).thenReturn(1);

        roleService.addRole(dto);

        verify(roleMapper).insert(role);
    }

    @Test
    @DisplayName("新增：企业内角色代码重复时拒绝保存")
    void addRole_duplicateCode() {
        RoleAddDTO dto = new RoleAddDTO();
        dto.setRoleName("财务");
        dto.setRoleCode("finance");
        when(roleConvert.roleAddDTOTORole(dto)).thenReturn(buildRole(null, "财务", "finance", (byte) 0));
        when(roleMapper.countByEnterpriseAndRoleCode(1L, "finance", null)).thenReturn(1L);

        RuntimeException ex = assertThrows(RuntimeException.class, () -> roleService.addRole(dto));

        assertEquals("角色代码在当前企业内已存在", ex.getMessage());
        verify(roleMapper, never()).insert(any(Role.class));
    }

    @Test
    @DisplayName("新增：insert 返回 0 时抛异常")
    void addRole_saveFail() {
        RoleAddDTO dto = new RoleAddDTO();
        dto.setRoleName("财务");

        Role role = new Role();
        role.setRoleCode("finance");
        when(roleConvert.roleAddDTOTORole(dto)).thenReturn(role);
        when(roleMapper.insert(any(Role.class))).thenReturn(0);

        assertThrows(RuntimeException.class, () -> roleService.addRole(dto));
    }

    // ---------------------------------------------------------------- 修改

    @Test
    @DisplayName("修改：DTO 为 null 直接抛异常")
    void updateRole_nullDto() {
        assertThrows(RuntimeException.class, () -> roleService.updateRole(null));
        verify(roleMapper, never()).updateById(any(Role.class));
    }

    @Test
    @DisplayName("修改：角色不存在抛异常，不执行更新")
    void updateRole_roleNotFound() {
        RoleUpdateDTO dto = new RoleUpdateDTO();
        dto.setRoleId(30L);

        when(roleMapper.selectById(30L)).thenReturn(null);

        RuntimeException ex = assertThrows(RuntimeException.class, () -> roleService.updateRole(dto));
        assertEquals("角色不存在", ex.getMessage());
        verify(roleMapper, never()).updateById(any(Role.class));
    }

    @Test
    @DisplayName("修改：系统内置角色不允许修改")
    void updateRole_systemRole() {
        RoleUpdateDTO dto = new RoleUpdateDTO();
        dto.setRoleId(9L);
        dto.setRoleName("超管");

        Role exists = buildRole(9L, "超管", "admin", (byte) 1);
        when(roleMapper.selectById(9L)).thenReturn(exists);

        RuntimeException ex = assertThrows(RuntimeException.class, () -> roleService.updateRole(dto));
        assertEquals("系统角色不可修改", ex.getMessage());
        verify(roleMapper, never()).updateById(any(Role.class));
    }

    @Test
    @DisplayName("修改：普通角色更新成功")
    void updateRole_success() {
        RoleUpdateDTO dto = new RoleUpdateDTO();
        dto.setRoleId(3L);
        dto.setRoleName("财务2");

        Role exists = buildRole(3L, "财务", "finance", (byte) 0);
        when(roleMapper.selectById(3L)).thenReturn(exists);
        when(roleConvert.roleUpdateDTOTORole(dto)).thenReturn(buildRole(3L, "财务2", "finance", (byte) 0));
        when(roleMapper.updateById(any(Role.class))).thenReturn(1);

        roleService.updateRole(dto);

        verify(roleMapper).updateById(any(Role.class));
    }

    @Test
    @DisplayName("修改：updateById 返回 0 时抛异常")
    void updateRole_updateFail() {
        RoleUpdateDTO dto = new RoleUpdateDTO();
        dto.setRoleId(4L);

        when(roleMapper.selectById(4L)).thenReturn(buildRole(4L, "财务", "finance", (byte) 0));
        when(roleConvert.roleUpdateDTOTORole(dto)).thenReturn(new Role());
        when(roleMapper.updateById(any(Role.class))).thenReturn(0);

        assertThrows(RuntimeException.class, () -> roleService.updateRole(dto));
    }

    // ---------------------------------------------------------------- 删除

    @Test
    @DisplayName("删除：角色ID为 null 抛异常")
    void deleteRole_nullId() {
        assertThrows(RuntimeException.class, () -> roleService.deleteRole(null));
        verify(roleMapper, never()).deleteById(anyLong());
    }

    @Test
    @DisplayName("删除：角色不存在抛异常")
    void deleteRole_notFound() {
        when(roleMapper.selectById(5L)).thenReturn(null);

        RuntimeException ex = assertThrows(RuntimeException.class, () -> roleService.deleteRole(5L));
        assertEquals("角色不存在", ex.getMessage());
    }

    @Test
    @DisplayName("删除：系统内置角色不允许删除")
    void deleteRole_systemRole() {
        when(roleMapper.selectById(6L)).thenReturn(buildRole(6L, "超管", "admin", (byte) 1));

        RuntimeException ex = assertThrows(RuntimeException.class, () -> roleService.deleteRole(6L));
        assertEquals("系统角色不可删除", ex.getMessage());
        verify(roleMapper, never()).deleteById(anyLong());
    }

    @Test
    @DisplayName("删除：普通角色删除成功")
    void deleteRole_success() {
        when(roleMapper.selectById(7L)).thenReturn(buildRole(7L, "临时角色", "temp", (byte) 0));
        when(roleMapper.deleteById(7L)).thenReturn(1);

        roleService.deleteRole(7L);

        verify(roleMapper).deleteById(7L);
        verify(roleEmployeeMapper).delete(any());
        verify(roleMenuMapper).delete(any());
        verify(roleDataScopeMapper).delete(any());
    }

    @Test
    @DisplayName("删除：deleteById 返回 0 时抛异常")
    void deleteRole_deleteFail() {
        when(roleMapper.selectById(8L)).thenReturn(buildRole(8L, "临时角色", "temp", (byte) 0));
        when(roleMapper.deleteById(8L)).thenReturn(0);

        assertThrows(RuntimeException.class, () -> roleService.deleteRole(8L));
    }


    @Test
    @DisplayName("查询：角色列表必须带 enterprise_id 条件")
    void listRoles_appliesEnterpriseFilter() {
        when(roleMapper.selectList(any())).thenReturn(new ArrayList<>());

        roleService.listRoles();

        @SuppressWarnings("unchecked")
        ArgumentCaptor<Wrapper<Role>> captor = ArgumentCaptor.forClass(Wrapper.class);
        verify(roleMapper).selectList(captor.capture());
        assertTrue(captor.getValue().getSqlSegment().contains("enterprise_id"));
    }

    @Test
    @DisplayName("修改：其他企业的角色按不存在处理")
    void updateRole_rejectsOtherEnterprise() {
        RoleUpdateDTO dto = new RoleUpdateDTO();
        dto.setRoleId(30L);
        Role role = buildRole(30L, "外部角色", "external", (byte) 0);
        role.setEnterpriseId(2L);
        when(roleMapper.selectById(30L)).thenReturn(role);

        RuntimeException ex = assertThrows(RuntimeException.class, () -> roleService.updateRole(dto));

        assertEquals("角色不存在", ex.getMessage());
        verify(roleMapper, never()).updateById(any(Role.class));
    }

    /** 构造一个 Role 测试对象 */
    private Role buildRole(Long roleId, String roleName, String roleCode, Byte systemFlag) {
        Role role = new Role();
        role.setRoleId(roleId);
        role.setRoleName(roleName);
        role.setRoleCode(roleCode);
        role.setSystemFlag(systemFlag);
        role.setEnterpriseId(1L);
        return role;
    }
}
