package com.zeroone.star.statistics.controller;

import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.query.j10.sale.SalesTargetQuery;
import com.zeroone.star.project.query.j10.sale.SalesReceiveQuery;
import com.zeroone.star.project.dto.j10.sale.SalesReceiveFilterDTO;
import com.zeroone.star.statistics.service.SalesStatisticsService;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.mockito.ArgumentCaptor;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;
import java.time.LocalDate;
import java.util.List;
import static org.junit.jupiter.api.Assertions.*;
import static org.mockito.Mockito.*;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.*;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.*;

class SalesStatisticsContractTest {
    private MockMvc mvc;
    private SalesStatisticsService service;
    private UserHolder users;

    @BeforeEach
    void setup() {
        service = mock(SalesStatisticsService.class);
        users = mock(UserHolder.class);
        when(users.getCurrentUser()).thenReturn(UserDTO.builder().enterpriseId(77L).build());
        var controller = new StatisticsController(null, null, null, null, null, users);
        ReflectionTestUtils.setField(controller, "salesStatisticsService", service);
        mvc = MockMvcBuilders.standaloneSetup(controller).build();
    }

    @Test
    void targetValidatesAndUsesAuthenticatedEnterprise() throws Exception {
        mvc.perform(get("/statistics/sale/query-sales-target")).andExpect(status().isBadRequest());
        mvc.perform(get("/statistics/sale/query-sales-target").param("year", "2026").param("pageIndex", "0"))
                .andExpect(status().isBadRequest());
        when(service.queryTargets(eq(77L), any())).thenReturn(new PageDTO<>(1L,10L,0L,0L,List.of()));
        mvc.perform(get("/statistics/sale/query-sales-target").param("year", "2026").param("enterpriseId", "999"))
                .andExpect(status().isOk()).andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()));
        var query = ArgumentCaptor.forClass(SalesTargetQuery.class);
        verify(service).queryTargets(eq(77L), query.capture());
        assertEquals(2026, query.getValue().getYear());
        assertEquals(10, query.getValue().getPageSize());
        mvc.perform(post("/statistics/sale/query-sales-target")).andExpect(status().isMethodNotAllowed());
    }

    @Test
    void receiveBindsNestedMonthAndEmployeeFilters() throws Exception {
        mvc.perform(get("/statistics/sale/query-receive-amount")
                .param("filter.businessStartDate", "2026-01-20").param("filter.employeeIdList", "15", "16"))
                .andExpect(status().isOk());
        var query = ArgumentCaptor.forClass(SalesReceiveQuery.class);
        verify(service).queryReceivables(eq(77L), query.capture());
        assertEquals(LocalDate.of(2026,1,20), query.getValue().getFilter().getBusinessStartDate());
        assertEquals(List.of(15L,16L), query.getValue().getFilter().getEmployeeIdList());
        mvc.perform(get("/statistics/sale/query-receive-amount").param("filter.businessStartDate", "wrong-date"))
                .andExpect(status().isBadRequest());
        mvc.perform(get("/statistics/sale/query-receive-amount").param("pageSize", "0"))
                .andExpect(status().isBadRequest());
    }

    @Test
    void exportReturnsAttachmentAndBindsUnpagedFilters() throws Exception {
        when(service.exportReceivables(eq(77L), any())).thenReturn(new byte[]{80,75});
        mvc.perform(get("/statistics/sale/export-receive-amount").param("employeeIdList", "15", "16"))
                .andExpect(status().isOk()).andExpect(header().string("Content-Type", "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"))
                .andExpect(header().exists("Content-Disposition")).andExpect(content().bytes(new byte[]{80,75}));
        var filter = ArgumentCaptor.forClass(SalesReceiveFilterDTO.class);
        verify(service).exportReceivables(eq(77L), filter.capture());
        assertEquals(List.of(15L,16L), filter.getValue().getEmployeeIdList());
        when(service.exportReceivables(eq(77L), any())).thenThrow(new IllegalArgumentException("invalid month"));
        mvc.perform(get("/statistics/sale/export-receive-amount")).andExpect(status().isBadRequest());
    }

    @Test
    void missingEnterpriseNeverFallsBackToAnotherCompany() throws Exception {
        when(users.getCurrentUser()).thenReturn(null);
        mvc.perform(get("/statistics/sale/query-sales-target").param("year", "2026"))
                .andExpect(jsonPath("$.code").value(ResultStatus.UNAUTHORIZED.getCode()));
        mvc.perform(get("/statistics/sale/query-receive-amount"))
                .andExpect(jsonPath("$.code").value(ResultStatus.UNAUTHORIZED.getCode()));
        mvc.perform(get("/statistics/sale/export-receive-amount")).andExpect(status().isUnauthorized());
        verifyNoInteractions(service);
    }

    @Test
    void businessValidationIsNotReportedAsSuccess() throws Exception {
        when(service.queryReceivables(eq(77L), any())).thenThrow(new IllegalArgumentException("开始月份不能晚于结束月份"));
        mvc.perform(get("/statistics/sale/query-receive-amount"))
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
    }
}
