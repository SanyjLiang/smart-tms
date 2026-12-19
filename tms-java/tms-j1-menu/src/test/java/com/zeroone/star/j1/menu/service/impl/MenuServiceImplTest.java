package com.zeroone.star.j1.menu.service.impl;

import com.baomidou.mybatisplus.core.conditions.Wrapper;
import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.core.metadata.TableInfoHelper;
import com.zeroone.star.j1.menu.entity.Menu;
import com.zeroone.star.j1.menu.mapper.MenuMapper;
import com.zeroone.star.project.components.cache.PermissionCacheEvictor;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j1.menu.MenuModifyDTO;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.BeforeAll;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.apache.ibatis.builder.MapperBuilderAssistant;
import org.springframework.test.util.ReflectionTestUtils;

import java.util.List;

import static org.mockito.ArgumentMatchers.any;
import static org.mockito.ArgumentMatchers.anyLong;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

@ExtendWith(MockitoExtension.class)
class MenuServiceImplTest {

    @BeforeAll
    static void initTableInfo() {
        MapperBuilderAssistant assistant = new MapperBuilderAssistant(new MybatisConfiguration(), "");
        assistant.setCurrentNamespace("com.zeroone.star.j1.menu.mapper.MenuMapper");
        TableInfoHelper.initTableInfo(assistant, Menu.class);
    }

    @Mock
    private MenuMapper menuMapper;
    @Mock
    private UserHolder userHolder;
    @Mock
    private PermissionCacheEvictor permissionCacheEvictor;

    private MenuServiceImpl menuService;

    @BeforeEach
    void setUp() {
        menuService = new MenuServiceImpl();
        ReflectionTestUtils.setField(menuService, "baseMapper", menuMapper);
        ReflectionTestUtils.setField(menuService, "userHolder", userHolder);
        ReflectionTestUtils.setField(menuService, "permissionCacheEvictor", permissionCacheEvictor);
        UserDTO user = UserDTO.builder().id("10").build();
        when(userHolder.getCurrentUser()).thenReturn(user);
    }

    @Test
    void modifyMenuShouldEvictAffectedUsersAfterChange() {
        MenuModifyDTO dto = new MenuModifyDTO();
        dto.setMenuId(5L);
        dto.setParentId(0L);
        Menu existing = new Menu();
        existing.setMenuId(5L);
        existing.setParentId(0L);
        when(menuMapper.selectOne(any(Wrapper.class))).thenReturn(existing);
        when(menuMapper.selectAffectedEmployeeIdsByMenuId(5L)).thenReturn(List.of(10L, 11L));
        when(menuMapper.updateById(any(Menu.class))).thenReturn(1);

        menuService.modifyMenu(dto);

        verify(permissionCacheEvictor).evictAfterCommit(List.of(10L, 11L));
    }

    @Test
    void removeMenuShouldEvictAffectedUsersAfterChange() {
        Menu existing = new Menu();
        existing.setMenuId(5L);
        existing.setParentId(0L);
        when(menuMapper.selectOne(any(Wrapper.class))).thenReturn(existing);
        when(menuMapper.selectAffectedEmployeeIdsByMenuId(5L)).thenReturn(List.of(10L, 11L));
        when(menuMapper.selectCount(any(Wrapper.class))).thenReturn(0L);
        when(menuMapper.updateById(any(Menu.class))).thenReturn(1);

        menuService.removeMenu(5L);

        verify(permissionCacheEvictor).evictAfterCommit(List.of(10L, 11L));
    }
}
