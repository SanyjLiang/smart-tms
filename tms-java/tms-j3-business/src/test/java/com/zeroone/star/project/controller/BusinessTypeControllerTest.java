package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j3.businesstype.BusinessTypeQuery;
import com.zeroone.star.project.service.IBusinessTypeService;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeNameVO;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeVO;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.mockito.ArgumentCaptor;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.test.autoconfigure.web.servlet.WebMvcTest;
import org.springframework.boot.test.mock.mockito.MockBean;
import org.springframework.test.web.servlet.MockMvc;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

@WebMvcTest(controllers = BusinessTypeController.class,
        properties = "spring.config.name=test-application")
class BusinessTypeControllerTest {

    @Autowired
    private MockMvc mockMvc;

    @MockBean
    private IBusinessTypeService businessTypeService;

    @Test
    @DisplayName("GET /business-type/query-names 返回启用业务类型名称列表")
    void queryBusinessTypeNamesReturnsSuccessList() throws Exception {
        BusinessTypeNameVO item = new BusinessTypeNameVO();
        item.setBusinessTypeId(1L);
        item.setBusinessTypeName("出口海运");
        item.setBusinessTypeCode("EXPORT_SEA");
        when(businessTypeService.listNames()).thenReturn(List.of(item));

        mockMvc.perform(get("/business-type/query-names"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data[0].businessTypeId").value(1))
                .andExpect(jsonPath("$.data[0].businessTypeName").value("出口海运"))
                .andExpect(jsonPath("$.data[0].businessTypeCode").value("EXPORT_SEA"));
    }

    @Test
    @DisplayName("GET /business-type/query-list 默认分页参数与筛选条件绑定")
    void queryBusinessTypeListBindsDefaultsAndFilters() throws Exception {
        BusinessTypeVO row = new BusinessTypeVO();
        row.setBusinessTypeId(1L);
        row.setBusinessTypeName("出口海运");
        row.setBusinessTypeCode("EXPORT_SEA");
        row.setTripType(1);
        row.setDefaultFlag(0);
        row.setDisabledFlag(0);
        row.setCreateUserName("张明");
        row.setCreateTime(LocalDateTime.of(2026, 11, 20, 10, 0, 0));

        PageDTO<BusinessTypeVO> page = new PageDTO<>();
        page.setPageIndex(1L);
        page.setPageSize(10L);
        page.setTotal(1L);
        page.setPages(1L);
        page.setRows(List.of(row));
        when(businessTypeService.pageList(any(BusinessTypeQuery.class))).thenReturn(page);

        mockMvc.perform(get("/business-type/query-list")
                        .param("keyword", "海运")
                        .param("createTimeBegin", "2026-11-01")
                        .param("createTimeEnd", "2026-11-24")
                        .param("disabledFlag", "0")
                        .param("tripType", "1"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data.pageIndex").value(1))
                .andExpect(jsonPath("$.data.pageSize").value(10))
                .andExpect(jsonPath("$.data.total").value(1))
                .andExpect(jsonPath("$.data.rows[0].businessTypeCode").value("EXPORT_SEA"));

        ArgumentCaptor<BusinessTypeQuery> captor = ArgumentCaptor.forClass(BusinessTypeQuery.class);
        verify(businessTypeService).pageList(captor.capture());
        BusinessTypeQuery bound = captor.getValue();
        assertThat(bound.getPageIndex()).isEqualTo(1L);
        assertThat(bound.getPageSize()).isEqualTo(10L);
        assertThat(bound.getKeyword()).isEqualTo("海运");
        assertThat(bound.getCreateTimeBegin()).isEqualTo(LocalDate.of(2026, 11, 1));
        assertThat(bound.getCreateTimeEnd()).isEqualTo(LocalDate.of(2026, 11, 24));
        assertThat(bound.getDisabledFlag()).isEqualTo(0);
        assertThat(bound.getTripType()).isEqualTo(1);
    }
}
