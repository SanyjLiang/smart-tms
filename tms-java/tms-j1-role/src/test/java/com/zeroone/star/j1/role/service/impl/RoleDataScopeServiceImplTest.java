package com.zeroone.star.j1.role.service.impl;

import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.core.conditions.Wrapper;
import com.baomidou.mybatisplus.core.metadata.TableInfoHelper;
import com.zeroone.star.j1.role.convert.RoleDataScopeConvert;
import com.zeroone.star.j1.role.entity.Role;
import com.zeroone.star.j1.role.entity.RoleDataScope;
import com.zeroone.star.j1.role.enums.DataScopeTypeEnum;
import com.zeroone.star.j1.role.enums.DataScopeViewTypeEnum;
import com.zeroone.star.j1.role.mapper.RoleDataScopeMapper;
import com.zeroone.star.j1.role.mapper.RoleMapper;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j1.role.SaveRoleDataScopeDTO;
import com.zeroone.star.project.vo.j1.role.DataScopeOptionVO;
import com.zeroone.star.project.vo.j1.role.DataScopeViewOptionVO;
import com.zeroone.star.project.vo.j1.role.RoleDataScopeVO;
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
import java.util.Collection;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.ArgumentMatchers.anyCollection;
import static org.mockito.ArgumentMatchers.anyLong;
import static org.mockito.Mockito.doReturn;
import static org.mockito.Mockito.inOrder;
import static org.mockito.Mockito.lenient;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.spy;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.verifyNoInteractions;
import static org.mockito.Mockito.when;

/**
 * 角色-数据范围服务单元测试。
 * <p>
 * 纯 Mockito 测试：不启动 Spring 容器、不连接数据库，只验证业务判断逻辑。
 * </p>
 *
 * @author lsj
 * @since 2026-11-27
 */
@ExtendWith(MockitoExtension.class)
class RoleDataScopeServiceImplTest {

    @Mock
    private RoleMapper roleMapper;

    @Mock
    private RoleDataScopeMapper roleDataScopeMapper;

    @Mock
    private RoleDataScopeConvert roleDataScopeConvert;

    @Mock
    private UserHolder userHolder;

    private RoleDataScopeServiceImpl roleDataScopeService;

    /**
     * Lambda 形式的 Wrapper 需要 MyBatis-Plus 的 TableInfo 缓存才能把方法引用解析成列名，
     * 纯单元测试没有启动 MyBatis，这里手工初始化一次。
     */
    @BeforeAll
    static void initTableInfo() {
        MapperBuilderAssistant assistant = new MapperBuilderAssistant(new MybatisConfiguration(), "");
        assistant.setCurrentNamespace("com.zeroone.star.j1.role.mapper.RoleDataScopeMapper");
        TableInfoHelper.initTableInfo(assistant, RoleDataScope.class);
    }

    @BeforeEach
    void setUp() {
        roleDataScopeService = spy(new RoleDataScopeServiceImpl(roleMapper, roleDataScopeConvert));
        ReflectionTestUtils.setField(roleDataScopeService, "baseMapper", roleDataScopeMapper);
        ReflectionTestUtils.setField(roleDataScopeService, "userHolder", userHolder);
        lenient().when(userHolder.getCurrentEnterpriseId()).thenReturn(1L);
    }

    // ---------------------------------------------------------------- 可选数据范围

    @Test
    @DisplayName("可选范围：2 个业务项，每项都带 4 个可见范围")
    void options_allTypes() {
        mockEnumConvert();

        List<DataScopeOptionVO> result = roleDataScopeService.getDataScopeOptions();

        assertEquals(DataScopeTypeEnum.values().length, result.size());

        DataScopeOptionVO order = result.get(0);
        assertEquals(DataScopeTypeEnum.ORDER.getValue().intValue(), order.getDataScopeType().intValue());
        assertEquals("订单", order.getDataScopeTypeName());
        assertEquals(4, order.getViewTypeList().size());
        assertEquals(DataScopeViewTypeEnum.ME.getValue().intValue(),
                order.getViewTypeList().get(0).getViewType().intValue());
        assertEquals("本人", order.getViewTypeList().get(0).getViewTypeName());
        assertEquals(DataScopeViewTypeEnum.ALL.getValue().intValue(),
                order.getViewTypeList().get(3).getViewType().intValue());
        assertEquals("全部", order.getViewTypeList().get(3).getViewTypeName());

        DataScopeOptionVO waybill = result.get(1);
        assertEquals(DataScopeTypeEnum.WAYBILL.getValue().intValue(), waybill.getDataScopeType().intValue());
        assertEquals("运单", waybill.getDataScopeTypeName());
        assertEquals(4, waybill.getViewTypeList().size());
    }

    // ---------------------------------------------------------------- 查询已保存的数据范围

    @Test
    @DisplayName("查询：按 roleId 取到配置并转换")
    void get_normal() {
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));
        when(roleDataScopeMapper.selectList(any()))
                .thenReturn(List.of(buildEntity(1, 1, 5L), buildEntity(2, 10, 5L)));
        when(roleDataScopeConvert.roleDataScopeListToVOList(any()))
                .thenReturn(List.of(buildVO(1, 1), buildVO(2, 10)));

        List<RoleDataScopeVO> result = roleDataScopeService.getRoleDataScope(5L);

        assertEquals(2, result.size());
        assertEquals(1, result.get(0).getDataScopeType().intValue());
        assertEquals(1, result.get(0).getViewType().intValue());
        assertEquals(10, result.get(1).getViewType().intValue());
    }

    @Test
    @DisplayName("查询：角色没有配置时返回空集合")
    void get_empty() {
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));
        when(roleDataScopeMapper.selectList(any())).thenReturn(new ArrayList<>());
        when(roleDataScopeConvert.roleDataScopeListToVOList(any())).thenReturn(new ArrayList<>());

        List<RoleDataScopeVO> result = roleDataScopeService.getRoleDataScope(5L);

        assertTrue(result.isEmpty());
    }

    @Test
    @DisplayName("查询：查询条件必须带 role_id")
    void get_wrapperContainsRoleId() {
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));
        when(roleDataScopeMapper.selectList(any())).thenReturn(new ArrayList<>());
        when(roleDataScopeConvert.roleDataScopeListToVOList(any())).thenReturn(new ArrayList<>());

        roleDataScopeService.getRoleDataScope(5L);

        @SuppressWarnings("unchecked")
        ArgumentCaptor<Wrapper<RoleDataScope>> captor = ArgumentCaptor.forClass(Wrapper.class);
        verify(roleDataScopeMapper).selectList(captor.capture());
        assertTrue(captor.getValue().getSqlSegment().contains("role_id"));
    }

    // ---------------------------------------------------------------- 保存

    @Test
    @DisplayName("保存：dto 为 null 直接失败")
    void save_nullDto() {
        assertThrows(RuntimeException.class, () -> roleDataScopeService.saveRoleDataScope(null));
        verifyNoInteractions(roleMapper);
    }

    @Test
    @DisplayName("保存：配置项为 null 抛异常")
    void save_nullItemList() {
        SaveRoleDataScopeDTO dto = buildDto(5L, null);

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleDataScopeService.saveRoleDataScope(dto));

        assertEquals("数据范围配置不能为空", ex.getMessage());
        verify(roleMapper, never()).selectById(anyLong());
    }

    @Test
    @DisplayName("保存：配置项为空集合表示清空该角色的数据范围")
    void save_emptyItemListClears() {
        SaveRoleDataScopeDTO dto = buildDto(5L, new ArrayList<>());
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));

        String result = roleDataScopeService.saveRoleDataScope(dto);

        assertEquals("保存成功", result);
        verify(roleDataScopeMapper).delete(any());
        verify(roleDataScopeService, never()).saveBatch(anyCollection());
    }

    @Test
    @DisplayName("保存：角色不存在抛异常")
    void save_roleNotFound() {
        SaveRoleDataScopeDTO dto = buildDto(5L, List.of(buildItem(1, 1)));
        when(roleMapper.selectById(5L)).thenReturn(null);

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleDataScopeService.saveRoleDataScope(dto));

        assertEquals("角色不存在", ex.getMessage());
        verify(roleDataScopeMapper, never()).delete(any());
    }

    @Test
    @DisplayName("保存：业务项编号未知抛异常")
    void save_unknownDataScopeType() {
        SaveRoleDataScopeDTO dto = buildDto(5L, List.of(buildItem(99, 1)));
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleDataScopeService.saveRoleDataScope(dto));

        assertEquals("未知的数据范围业务：99", ex.getMessage());
        verify(roleDataScopeMapper, never()).delete(any());
    }

    @Test
    @DisplayName("保存：业务项编号为 null 抛异常")
    void save_nullDataScopeType() {
        SaveRoleDataScopeDTO dto = buildDto(5L, List.of(buildItem(null, 1)));
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleDataScopeService.saveRoleDataScope(dto));

        assertEquals("未知的数据范围业务：null", ex.getMessage());
    }

    @Test
    @DisplayName("保存：可见范围未知抛异常")
    void save_unknownViewType() {
        SaveRoleDataScopeDTO dto = buildDto(5L, List.of(buildItem(1, 99)));
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleDataScopeService.saveRoleDataScope(dto));

        assertEquals("未知的可见范围：99", ex.getMessage());
        verify(roleDataScopeMapper, never()).delete(any());
    }

    @Test
    @DisplayName("保存：可见范围为 null 抛异常")
    void save_nullViewType() {
        SaveRoleDataScopeDTO dto = buildDto(5L, List.of(buildItem(1, null)));
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleDataScopeService.saveRoleDataScope(dto));

        assertEquals("未知的可见范围：null", ex.getMessage());
    }

    @Test
    @DisplayName("保存：同一业务项重复提交抛异常")
    void save_duplicateDataScopeType() {
        SaveRoleDataScopeDTO dto = buildDto(5L, List.of(buildItem(1, 1), buildItem(1, 2)));
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));
        mockScopeItemConvert();

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleDataScopeService.saveRoleDataScope(dto));

        assertEquals("业务项重复提交：1", ex.getMessage());
        verify(roleDataScopeMapper, never()).delete(any());
    }

    @Test
    @DisplayName("保存：先按 role_id 删旧配置，再批量插入新配置")
    void save_success() {
        SaveRoleDataScopeDTO dto = buildDto(5L, List.of(buildItem(1, 1), buildItem(2, 10)));
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));
        mockScopeItemConvert();
        doReturn(true).when(roleDataScopeService).saveBatch(anyCollection());

        String result = roleDataScopeService.saveRoleDataScope(dto);

        assertEquals("保存成功", result);

        InOrder inOrder = inOrder(roleDataScopeMapper, roleDataScopeService);
        inOrder.verify(roleDataScopeMapper).delete(any());
        inOrder.verify(roleDataScopeService).saveBatch(anyCollection());

        @SuppressWarnings("unchecked")
        ArgumentCaptor<Wrapper<RoleDataScope>> deleteCaptor = ArgumentCaptor.forClass(Wrapper.class);
        verify(roleDataScopeMapper).delete(deleteCaptor.capture());
        assertTrue(deleteCaptor.getValue().getSqlSegment().contains("role_id"));

        @SuppressWarnings("unchecked")
        ArgumentCaptor<Collection<RoleDataScope>> saveCaptor = ArgumentCaptor.forClass(Collection.class);
        verify(roleDataScopeService).saveBatch(saveCaptor.capture());

        List<RoleDataScope> saved = new ArrayList<>(saveCaptor.getValue());
        assertEquals(2, saved.size());
        assertEquals(5L, saved.get(0).getRoleId().longValue());
        assertEquals(1, saved.get(0).getDataScopeType().intValue());
        assertEquals(1, saved.get(0).getViewType().intValue());
        assertEquals(2, saved.get(1).getDataScopeType().intValue());
        assertEquals(10, saved.get(1).getViewType().intValue());
    }

    @Test
    @DisplayName("保存：批量插入失败抛异常，旧配置已删需回滚")
    void save_saveBatchFail() {
        SaveRoleDataScopeDTO dto = buildDto(5L, List.of(buildItem(1, 1)));
        when(roleMapper.selectById(5L)).thenReturn(buildRole(5L));
        mockScopeItemConvert();
        doReturn(false).when(roleDataScopeService).saveBatch(anyCollection());

        RuntimeException ex = assertThrows(RuntimeException.class,
                () -> roleDataScopeService.saveRoleDataScope(dto));

        assertEquals("保存角色数据范围失败", ex.getMessage());
        // 旧配置已经删掉了，说明事务必须回滚
        verify(roleDataScopeMapper).delete(any());
    }

    // ---------------------------------------------------------------- 辅助方法

    /** 让 mock 的枚举转换器把 value / name 复制到 VO */
    private void mockEnumConvert() {
        when(roleDataScopeConvert.dataScopeTypeEnumToVO(any())).thenAnswer(invocation -> {
            DataScopeTypeEnum source = invocation.getArgument(0);
            DataScopeOptionVO vo = new DataScopeOptionVO();
            vo.setDataScopeType(source.getValue());
            vo.setDataScopeTypeName(source.getName());
            return vo;
        });
        when(roleDataScopeConvert.viewTypeEnumToVO(any())).thenAnswer(invocation -> {
            DataScopeViewTypeEnum source = invocation.getArgument(0);
            DataScopeViewOptionVO vo = new DataScopeViewOptionVO();
            vo.setViewType(source.getValue());
            vo.setViewTypeName(source.getName());
            return vo;
        });
    }

    /** 让 mock 的 ScopeItem 转换器把业务项编号和可见范围复制到实体 */
    private void mockScopeItemConvert() {
        when(roleDataScopeConvert.scopeItemToEntity(any())).thenAnswer(invocation -> {
            SaveRoleDataScopeDTO.ScopeItem source = invocation.getArgument(0);
            RoleDataScope entity = new RoleDataScope();
            entity.setDataScopeType(source.getDataScopeType());
            entity.setViewType(source.getViewType());
            return entity;
        });
    }

    private SaveRoleDataScopeDTO buildDto(Long roleId, List<SaveRoleDataScopeDTO.ScopeItem> items) {
        SaveRoleDataScopeDTO dto = new SaveRoleDataScopeDTO();
        dto.setRoleId(roleId);
        dto.setDataScopeItemList(items);
        return dto;
    }

    private SaveRoleDataScopeDTO.ScopeItem buildItem(Integer dataScopeType, Integer viewType) {
        SaveRoleDataScopeDTO.ScopeItem item = new SaveRoleDataScopeDTO.ScopeItem();
        item.setDataScopeType(dataScopeType);
        item.setViewType(viewType);
        return item;
    }

    private RoleDataScope buildEntity(Integer dataScopeType, Integer viewType, Long roleId) {
        RoleDataScope entity = new RoleDataScope();
        entity.setDataScopeType(dataScopeType);
        entity.setViewType(viewType);
        entity.setRoleId(roleId);
        return entity;
    }

    private RoleDataScopeVO buildVO(Integer dataScopeType, Integer viewType) {
        RoleDataScopeVO vo = new RoleDataScopeVO();
        vo.setDataScopeType(dataScopeType);
        vo.setViewType(viewType);
        return vo;
    }

    private Role buildRole(Long roleId) {
        Role role = new Role();
        role.setRoleId(roleId);
        role.setRoleName("测试角色");
        role.setSystemFlag((byte) 0);
        role.setEnterpriseId(1L);
        return role;
    }
}
