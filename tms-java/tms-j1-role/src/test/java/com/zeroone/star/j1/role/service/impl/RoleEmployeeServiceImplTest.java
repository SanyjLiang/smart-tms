package com.zeroone.star.j1.role.service.impl;

import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.core.conditions.Wrapper;
import com.baomidou.mybatisplus.core.metadata.TableInfoHelper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j1.role.entity.Role;
import com.zeroone.star.j1.role.entity.RoleEmployee;
import com.zeroone.star.j1.role.mapper.RoleEmployeeMapper;
import com.zeroone.star.j1.role.mapper.RoleMapper;
import com.zeroone.star.project.components.cache.PermissionCacheEvictor;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.role.RoleEmployeeBatchDTO;
import com.zeroone.star.project.query.j1.role.RoleEmployeeQuery;
import com.zeroone.star.project.vo.j1.role.RoleEmployeeVO;
import org.apache.ibatis.builder.MapperBuilderAssistant;
import org.junit.jupiter.api.BeforeAll;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.test.util.ReflectionTestUtils;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collection;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.ArgumentMatchers.anyCollection;
import static org.mockito.ArgumentMatchers.anyLong;
import static org.mockito.ArgumentMatchers.eq;
import static org.mockito.Mockito.doReturn;
import static org.mockito.Mockito.lenient;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.spy;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

/**
 * 角色-员工关联服务单元测试。
 * <p>
 * 纯 Mockito 测试：不启动 Spring 容器、不连接数据库，只验证业务判断逻辑。
 * </p>
 *
 * @author lsj
 * @since 2026-11-27
 */
@ExtendWith(MockitoExtension.class)
class RoleEmployeeServiceImplTest {

    @Mock
    private RoleEmployeeMapper roleEmployeeMapper;

    @Mock
    private RoleMapper roleMapper;

    @Mock
    private UserHolder userHolder;

    @Mock
    private PermissionCacheEvictor permissionCacheEvictor;

    private RoleEmployeeServiceImpl roleEmployeeService;

    /**
     * Lambda 形式的 Wrapper 需要 MyBatis-Plus 的 TableInfo 缓存才能把方法引用解析成列名，
     * 纯单元测试没有启动 MyBatis，这里手工初始化一次。
     */
    @BeforeAll
    static void initTableInfo() {
        MapperBuilderAssistant assistant = new MapperBuilderAssistant(new MybatisConfiguration(), "");
        assistant.setCurrentNamespace("com.zeroone.star.j1.role.mapper.RoleEmployeeMapper");
        TableInfoHelper.initTableInfo(assistant, RoleEmployee.class);
    }

    @BeforeEach
    void setUp() {
        roleEmployeeService = spy(new RoleEmployeeServiceImpl());
        ReflectionTestUtils.setField(roleEmployeeService, "baseMapper", roleEmployeeMapper);
        ReflectionTestUtils.setField(roleEmployeeService, "roleMapper", roleMapper);
        ReflectionTestUtils.setField(roleEmployeeService, "userHolder", userHolder);
        ReflectionTestUtils.setField(roleEmployeeService, "permissionCacheEvictor", permissionCacheEvictor);

        lenient().when(userHolder.getCurrentEnterpriseId()).thenReturn(1L);
        Role role = new Role();
        role.setRoleId(5L);
        role.setEnterpriseId(1L);
        lenient().when(roleMapper.selectById(anyLong())).thenReturn(role);
    }

    // ---------------------------------------------------------------- 查询

    @Test
    @DisplayName("查询：query 为 null 抛异常")
    void query_nullQuery() {
        assertThrows(RuntimeException.class, () -> roleEmployeeService.queryRoleEmployees(null));
        verify(roleEmployeeMapper, never()).queryRoleEmployeesPage(any(), any(), any(), any(), any(), any());
    }

    @Test
    @DisplayName("查询：roleId 为 null 抛异常")
    void query_nullRoleId() {
        RoleEmployeeQuery query = buildQuery(null);

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleEmployeeService.queryRoleEmployees(query));

        assertEquals("角色编号不能为空", ex.getMessage());
        verify(roleEmployeeMapper, never()).queryRoleEmployeesPage(any(), any(), any(), any(), any(), any());
    }

    @Test
    @DisplayName("查询：正常分页，PageDTO 的 total/pages/pageIndex/pageSize 与 rows 正确")
    void query_normal() {
        RoleEmployeeQuery query = buildQuery(5L);
        query.setPageIndex(2);
        query.setPageSize(10);

        when(roleEmployeeMapper.queryRoleEmployeesPage(any(), any(), any(), any(), any(), any()))
                .thenAnswer(invocation -> {
                    Page<RoleEmployeeVO> page = invocation.getArgument(0);
                    page.setTotal(25L);
                    page.setRecords(List.of(buildVO(101L, "张三"), buildVO(102L, "张四")));
                    return page;
                });

        PageDTO<RoleEmployeeVO> result = roleEmployeeService.queryRoleEmployees(query);

        assertEquals(25L, result.getTotal().longValue());
        assertEquals(3L, result.getPages().longValue());
        assertEquals(2L, result.getPageIndex().longValue());
        assertEquals(10L, result.getPageSize().longValue());
        assertEquals(2, result.getRows().size());
        assertEquals(101L, result.getRows().get(0).getEmployeeId().longValue());
        assertEquals("张三", result.getRows().get(0).getActualName());
    }

    @Test
    @DisplayName("查询：没有匹配数据时返回空 rows，total 为 0")
    void query_emptyResult() {
        RoleEmployeeQuery query = buildQuery(5L);

        when(roleEmployeeMapper.queryRoleEmployeesPage(any(), any(), any(), any(), any(), any()))
                .thenAnswer(invocation -> {
                    Page<RoleEmployeeVO> page = invocation.getArgument(0);
                    page.setTotal(0L);
                    page.setRecords(new ArrayList<>());
                    return page;
                });

        PageDTO<RoleEmployeeVO> result = roleEmployeeService.queryRoleEmployees(query);

        assertEquals(0L, result.getTotal().longValue());
        assertTrue(result.getRows().isEmpty());
    }

    @Test
    @DisplayName("查询：roleId / actualName / loginName / phone 原样透传给 Mapper")
    void query_filtersPassedThrough() {
        RoleEmployeeQuery query = buildQuery(5L);
        query.setActualName("张");
        query.setLoginName("zhangsan");
        query.setPhone("138");

        when(roleEmployeeMapper.queryRoleEmployeesPage(any(), any(), any(), any(), any(), any()))
                .thenAnswer(invocation -> {
                    Page<RoleEmployeeVO> page = invocation.getArgument(0);
                    page.setRecords(new ArrayList<>());
                    return page;
                });

        roleEmployeeService.queryRoleEmployees(query);

        verify(roleEmployeeMapper).queryRoleEmployeesPage(any(), eq(5L), eq(1L), eq("张"), eq("zhangsan"), eq("138"));
    }

    // ---------------------------------------------------------------- 批量添加

    @Test
    @DisplayName("添加：DTO 为 null 抛异常")
    void add_nullDto() {
        assertThrows(RuntimeException.class, () -> roleEmployeeService.addRoleEmployees(null));
        verify(roleEmployeeMapper, never()).selectList(any());
    }

    @Test
    @DisplayName("添加：roleId 为 null 抛异常")
    void add_nullRoleId() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(null, List.of(101L));

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleEmployeeService.addRoleEmployees(dto));

        assertEquals("角色编号不能为空", ex.getMessage());
        verify(roleEmployeeMapper, never()).selectList(any());
    }

    @Test
    @DisplayName("添加：employeeIds 为 null 抛异常")
    void add_nullEmployeeIds() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, null);

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleEmployeeService.addRoleEmployees(dto));

        assertEquals("员工编号集合不能为空", ex.getMessage());
        verify(roleEmployeeMapper, never()).selectList(any());
    }

    @Test
    @DisplayName("添加：employeeIds 为空集合抛异常")
    void add_emptyEmployeeIds() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, new ArrayList<>());

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleEmployeeService.addRoleEmployees(dto));

        assertEquals("员工编号集合不能为空", ex.getMessage());
        verify(roleEmployeeMapper, never()).selectList(any());
    }

    @Test
    @DisplayName("添加：全部是新员工，批量插入 roleId + employeeId")
    void add_allNew() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, List.of(101L, 102L));

        when(roleEmployeeMapper.selectValidEmployeeIds(anyCollection(), eq(1L))).thenReturn(List.of(101L, 102L));
        when(roleEmployeeMapper.selectList(any())).thenReturn(new ArrayList<>());
        doReturn(true).when(roleEmployeeService).saveBatch(anyCollection());

        roleEmployeeService.addRoleEmployees(dto);

        @SuppressWarnings("unchecked")
        ArgumentCaptor<Collection<RoleEmployee>> captor = ArgumentCaptor.forClass(Collection.class);
        verify(roleEmployeeService).saveBatch(captor.capture());

        List<RoleEmployee> saved = new ArrayList<>(captor.getValue());
        assertEquals(2, saved.size());
        assertEquals(5L, saved.get(0).getRoleId().longValue());
        assertEquals(101L, saved.get(0).getEmployeeId().longValue());
        assertEquals(102L, saved.get(1).getEmployeeId().longValue());
        verify(permissionCacheEvictor).evictAfterCommit(List.of(101L, 102L));
    }

    @Test
    @DisplayName("添加：部分已存在，只插入新增的员工")
    void add_partialExist() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, List.of(101L, 102L));

        when(roleEmployeeMapper.selectValidEmployeeIds(anyCollection(), eq(1L))).thenReturn(List.of(101L, 102L));
        when(roleEmployeeMapper.selectList(any())).thenReturn(List.of(buildRoleEmployee(5L, 101L)));
        doReturn(true).when(roleEmployeeService).saveBatch(anyCollection());

        roleEmployeeService.addRoleEmployees(dto);

        @SuppressWarnings("unchecked")
        ArgumentCaptor<Collection<RoleEmployee>> captor = ArgumentCaptor.forClass(Collection.class);
        verify(roleEmployeeService).saveBatch(captor.capture());

        List<RoleEmployee> saved = new ArrayList<>(captor.getValue());
        assertEquals(1, saved.size());
        assertEquals(102L, saved.get(0).getEmployeeId().longValue());
    }

    @Test
    @DisplayName("添加：全部已存在，不执行批量插入")
    void add_allExist() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, List.of(101L, 102L));

        when(roleEmployeeMapper.selectValidEmployeeIds(anyCollection(), eq(1L))).thenReturn(List.of(101L, 102L));
        when(roleEmployeeMapper.selectList(any())).thenReturn(
                List.of(buildRoleEmployee(5L, 101L), buildRoleEmployee(5L, 102L)));

        roleEmployeeService.addRoleEmployees(dto);

        verify(roleEmployeeService, never()).saveBatch(anyCollection());
    }

    @Test
    @DisplayName("添加：saveBatch 返回 false 抛异常")
    void add_saveBatchFail() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, List.of(101L));

        when(roleEmployeeMapper.selectValidEmployeeIds(anyCollection(), eq(1L))).thenReturn(List.of(101L));
        when(roleEmployeeMapper.selectList(any())).thenReturn(new ArrayList<>());
        doReturn(false).when(roleEmployeeService).saveBatch(anyCollection());

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleEmployeeService.addRoleEmployees(dto));

        assertEquals("批量添加员工到角色失败", ex.getMessage());
    }

    /**
     * 接口文档承诺"重复提交不报错"，同一请求内的重复 employeeId 必须先去重，
     * 否则会撞 t_role_employee 的唯一键 uk_role_employee(role_id, employee_id)。
     */
    @Test
    @DisplayName("添加：同一请求内重复的 employeeId 只插入一条")
    void add_duplicateIdInSameRequest() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, List.of(101L, 101L));

        when(roleEmployeeMapper.selectValidEmployeeIds(anyCollection(), eq(1L))).thenReturn(List.of(101L));
        when(roleEmployeeMapper.selectList(any())).thenReturn(new ArrayList<>());
        doReturn(true).when(roleEmployeeService).saveBatch(anyCollection());

        roleEmployeeService.addRoleEmployees(dto);

        @SuppressWarnings("unchecked")
        ArgumentCaptor<Collection<RoleEmployee>> captor = ArgumentCaptor.forClass(Collection.class);
        verify(roleEmployeeService).saveBatch(captor.capture());
        assertEquals(1, captor.getValue().size());
    }

    /**
     * employeeIds 里出现 null 时，若不先过滤会构造出 employeeId 为 null 的关联对象，
     * 而 t_role_employee.employee_id 是 NOT NULL，插入会直接失败。
     */
    @Test
    @DisplayName("添加：employeeIds 中的 null 元素被忽略")
    void add_nullElementInIds() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, Arrays.asList(101L, null));

        when(roleEmployeeMapper.selectValidEmployeeIds(anyCollection(), eq(1L))).thenReturn(List.of(101L));
        when(roleEmployeeMapper.selectList(any())).thenReturn(new ArrayList<>());
        doReturn(true).when(roleEmployeeService).saveBatch(anyCollection());

        roleEmployeeService.addRoleEmployees(dto);

        @SuppressWarnings("unchecked")
        ArgumentCaptor<Collection<RoleEmployee>> captor = ArgumentCaptor.forClass(Collection.class);
        verify(roleEmployeeService).saveBatch(captor.capture());
        assertEquals(1, captor.getValue().size());
    }

    @Test
    @DisplayName("添加：部分员工不存在或已离职，只插入有效员工")
    void add_partlyNotExist() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, List.of(101L, 999L));

        when(roleEmployeeMapper.selectValidEmployeeIds(anyCollection(), eq(1L))).thenReturn(List.of(101L));
        when(roleEmployeeMapper.selectList(any())).thenReturn(new ArrayList<>());
        doReturn(true).when(roleEmployeeService).saveBatch(anyCollection());

        roleEmployeeService.addRoleEmployees(dto);

        @SuppressWarnings("unchecked")
        ArgumentCaptor<Collection<RoleEmployee>> captor = ArgumentCaptor.forClass(Collection.class);
        verify(roleEmployeeService).saveBatch(captor.capture());

        List<RoleEmployee> saved = new ArrayList<>(captor.getValue());
        assertEquals(1, saved.size());
        assertEquals(101L, saved.get(0).getEmployeeId().longValue());
    }

    @Test
    @DisplayName("添加：传入的员工全部不存在或已离职，抛异常且不写库")
    void add_allEmployeeNotExist() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, List.of(998L, 999L));

        when(roleEmployeeMapper.selectValidEmployeeIds(anyCollection(), eq(1L))).thenReturn(new ArrayList<>());

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleEmployeeService.addRoleEmployees(dto));

        assertEquals("员工不存在或已离职", ex.getMessage());
        verify(roleEmployeeService, never()).saveBatch(anyCollection());
        verify(roleEmployeeMapper, never()).selectList(any());
    }

    // ---------------------------------------------------------------- 批量移除

    @Test
    @DisplayName("移除：DTO 为 null 抛异常")
    void remove_nullDto() {
        assertThrows(RuntimeException.class, () -> roleEmployeeService.removeRoleEmployees(null));
        verify(roleEmployeeMapper, never()).delete(any());
    }

    @Test
    @DisplayName("移除：roleId 为 null 抛异常")
    void remove_nullRoleId() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(null, List.of(101L));

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleEmployeeService.removeRoleEmployees(dto));

        assertEquals("角色编号不能为空", ex.getMessage());
        verify(roleEmployeeMapper, never()).delete(any());
    }

    @Test
    @DisplayName("移除：employeeIds 为空集合抛异常")
    void remove_emptyEmployeeIds() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, new ArrayList<>());

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleEmployeeService.removeRoleEmployees(dto));

        assertEquals("员工编号集合不能为空", ex.getMessage());
        verify(roleEmployeeMapper, never()).delete(any());
    }

    @Test
    @DisplayName("移除：删除条件必须同时带 role_id 和 employee_id")
    void remove_normal() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, List.of(101L, 102L));
        when(roleEmployeeMapper.delete(any())).thenReturn(2);

        roleEmployeeService.removeRoleEmployees(dto);

        @SuppressWarnings("unchecked")
        ArgumentCaptor<Wrapper<RoleEmployee>> captor = ArgumentCaptor.forClass(Wrapper.class);
        verify(roleEmployeeMapper).delete(captor.capture());

        String sqlSegment = captor.getValue().getSqlSegment();
        assertTrue(sqlSegment.contains("role_id"), "删除条件缺少 role_id：" + sqlSegment);
        assertTrue(sqlSegment.contains("employee_id"), "删除条件缺少 employee_id：" + sqlSegment);
    }

    @Test
    @DisplayName("移除：没有匹配到关联时按幂等语义直接成功")
    void remove_noMatch() {
        RoleEmployeeBatchDTO dto = buildBatchDTO(5L, List.of(101L));
        when(roleEmployeeMapper.delete(any())).thenReturn(0);

        roleEmployeeService.removeRoleEmployees(dto);

        verify(roleEmployeeMapper).delete(any());
    }

    // ---------------------------------------------------------------- 辅助方法

    private RoleEmployeeQuery buildQuery(Long roleId) {
        RoleEmployeeQuery query = new RoleEmployeeQuery();
        query.setRoleId(roleId);
        query.setPageIndex(1);
        query.setPageSize(10);
        return query;
    }

    private RoleEmployeeBatchDTO buildBatchDTO(Long roleId, List<Long> employeeIds) {
        RoleEmployeeBatchDTO dto = new RoleEmployeeBatchDTO();
        dto.setRoleId(roleId);
        dto.setEmployeeIds(employeeIds);
        return dto;
    }

    private RoleEmployee buildRoleEmployee(Long roleId, Long employeeId) {
        RoleEmployee roleEmployee = new RoleEmployee();
        roleEmployee.setRoleId(roleId);
        roleEmployee.setEmployeeId(employeeId);
        return roleEmployee;
    }

    private RoleEmployeeVO buildVO(Long employeeId, String actualName) {
        RoleEmployeeVO vo = new RoleEmployeeVO();
        vo.setEmployeeId(employeeId);
        vo.setActualName(actualName);
        return vo;
    }
}
