package com.zeroone.star.j1.role.controller;

import com.zeroone.star.j1.role.service.IRoleDataScopeService;
import com.zeroone.star.j1.role.service.IRoleEmployeeService;
import com.zeroone.star.j1.role.service.IRoleMenuService;
import com.zeroone.star.j1.role.service.IRoleService;
import com.zeroone.star.project.dto.j1.role.RoleAddDTO;
import com.zeroone.star.project.dto.j1.role.RoleEmployeeBatchDTO;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.http.MediaType;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;

import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.delete;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

@ExtendWith(MockitoExtension.class)
class RoleControllerBindingTest {

    @Mock
    private IRoleService roleService;
    @Mock
    private IRoleDataScopeService roleDataScopeService;
    @Mock
    private IRoleEmployeeService roleEmployeeService;
    @Mock
    private IRoleMenuService roleMenuService;

    private MockMvc mockMvc;

    @BeforeEach
    void setUp() {
        RoleController roleController = new RoleController();
        RoleDataScopeController dataScopeController = new RoleDataScopeController();
        RoleEmployeeController employeeController = new RoleEmployeeController();
        RoleMenuController menuController = new RoleMenuController();
        ReflectionTestUtils.setField(roleController, "roleService", roleService);
        ReflectionTestUtils.setField(dataScopeController, "roleDataScopeService", roleDataScopeService);
        ReflectionTestUtils.setField(employeeController, "roleEmployeeService", roleEmployeeService);
        ReflectionTestUtils.setField(menuController, "roleMenuService", roleMenuService);
        mockMvc = MockMvcBuilders.standaloneSetup(
                roleController, dataScopeController, employeeController, menuController).build();
    }

    @Test
    void shouldBindRoleRequestBodyAndPathVariables() throws Exception {
        mockMvc.perform(post("/management")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("{\"roleName\":\"财务\",\"roleCode\":\"finance\"}"))
                .andExpect(status().isOk());
        ArgumentCaptor<RoleAddDTO> addCaptor = ArgumentCaptor.forClass(RoleAddDTO.class);
        verify(roleService).addRole(addCaptor.capture());
        assertEquals("finance", addCaptor.getValue().getRoleCode());

        mockMvc.perform(delete("/management/5"))
                .andExpect(status().isOk());
        verify(roleService).deleteRole(5L);

        when(roleDataScopeService.getRoleDataScope(6L)).thenReturn(List.of());
        mockMvc.perform(get("/data-scopes/6"))
                .andExpect(status().isOk());
        verify(roleDataScopeService).getRoleDataScope(6L);

        when(roleMenuService.getMenuTree(7L)).thenReturn(null);
        mockMvc.perform(get("/menu-permissions/7"))
                .andExpect(status().isOk());
        verify(roleMenuService).getMenuTree(7L);
    }

    @Test
    void shouldBindEmployeeBatchRequestBody() throws Exception {
        mockMvc.perform(post("/employees")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("{\"roleId\":5,\"employeeIds\":[10,11]}"))
                .andExpect(status().isOk());

        ArgumentCaptor<RoleEmployeeBatchDTO> captor = ArgumentCaptor.forClass(RoleEmployeeBatchDTO.class);
        verify(roleEmployeeService).addRoleEmployees(captor.capture());
        assertEquals(5L, captor.getValue().getRoleId());
        assertEquals(List.of(10L, 11L), captor.getValue().getEmployeeIds());

        mockMvc.perform(delete("/employees")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("{\"roleId\":5,\"employeeIds\":[10]}"))
                .andExpect(status().isOk());
        verify(roleEmployeeService).removeRoleEmployees(any(RoleEmployeeBatchDTO.class));
    }

    @Test
    void shouldRejectInvalidRoleBody() throws Exception {
        mockMvc.perform(post("/management")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("{}"))
                .andExpect(status().isBadRequest());
    }
}
