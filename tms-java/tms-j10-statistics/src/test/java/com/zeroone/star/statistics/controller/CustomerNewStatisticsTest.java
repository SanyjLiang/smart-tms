package com.zeroone.star.statistics.controller;

import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j10.customer.CustomerMonthlyCountDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.statistics.mapper.CustomerStatisticsMapper;
import com.zeroone.star.statistics.service.impl.CustomerStatisticsServiceImpl;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;

import java.util.List;

import static org.mockito.Mockito.mock;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.verifyNoInteractions;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

/**
 * 获取客户统计信息（条件） 测试类
 *
 * @author Jacobzp
 */
class CustomerNewStatisticsTest {
    private static final String URL = "/statistics/customer/new/query";

    private UserHolder userHolder;
    private CustomerStatisticsMapper mapper;
    private MockMvc mvc;

    @BeforeEach
    void setUp() {
        userHolder = mock(UserHolder.class);
        mapper = mock(CustomerStatisticsMapper.class);
        var service = new CustomerStatisticsServiceImpl(mapper);
        var controller = new StatisticsController(null, service, null, null, null, userHolder);
        mvc = MockMvcBuilders.standaloneSetup(controller).build();
    }

    /**
     * 测试查询流程：查询 2026 年每月新增客户数时，接口会把请求中的负责人 ID 传给 Mapper，从登录用户获取企业 ID，并把缺失月份补成 0。
     */
    @Test
    void filtersByManagersAndUsesEnterpriseFromLoginContext() throws Exception {
        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().enterpriseId(77L).build()); // 返回一个企业 ID 为 77 的 UserDTO
        var march = new CustomerMonthlyCountDTO();
        march.setMonth("2026-03");
        march.setCount(2L);
        var managerIds = List.of(101L, 102L);
        when(mapper.countNewCustomersByMonth(77L, 2026, managerIds)).thenReturn(List.of(march));

        mvc.perform(get(URL).param("year", "2026")
                        .param("managerIdList", "101", "102").param("enterpriseId", "99"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()))
                .andExpect(jsonPath("$.data.monthList.length()").value(12))
                .andExpect(jsonPath("$.data.monthList[0].month").value("2026-01"))
                .andExpect(jsonPath("$.data.monthList[0].count").value(0))
                .andExpect(jsonPath("$.data.monthList[2].month").value("2026-03"))
                .andExpect(jsonPath("$.data.monthList[2].count").value(2))
                .andExpect(jsonPath("$.data.monthList[11].month").value("2026-12"))
                .andExpect(jsonPath("$.data.monthList[11].count").value(0));

        verify(mapper).countNewCustomersByMonth(77L, 2026, managerIds);
    }

    /**
     * 测试：没有查到新增客户时，接口仍然返回成功，并给出 12 个月的统计，每个月的数量都是 0
     */
    @Test
    void returnsTwelveZeroCountsWhenNoCustomersMatch() throws Exception {
        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().enterpriseId(77L).build());
        when(mapper.countNewCustomersByMonth(77L, 2026, List.of())).thenReturn(List.of());

        var response = mvc.perform(get(URL).param("year", "2026"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()))
                .andExpect(jsonPath("$.data.monthList.length()").value(12));
        for (int index = 0; index < 12; index++) {
            response.andExpect(jsonPath("$.data.monthList[%d].count", index).value(0));
        }

        verify(mapper).countNewCustomersByMonth(77L, 2026, List.of());
    }

    /**
     * 测试：登录上下文里没有可用的企业 ID 时，接口会拒绝查询，且不会调用 Mapper。
     */
    @Test
    void rejectsRequestsWithoutLoginEnterprise() throws Exception {
        mvc.perform(get(URL).param("year", "2026"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.UNAUTHORIZED.getCode()));

        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().id("1").build());
        mvc.perform(get(URL).param("year", "2026"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.UNAUTHORIZED.getCode()));

        verifyNoInteractions(mapper);
    }

    /**
     * 测试：接口会拒绝无效的年份或负责人 ID，并且这三种请求都不会触发数据库查询。
     */
    @Test
    void validatesYearAndManagerIds() throws Exception {
        mvc.perform(get(URL)).andExpect(status().isBadRequest());
        mvc.perform(get(URL).param("year", "10000")).andExpect(status().isBadRequest());

        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().enterpriseId(77L).build());
        mvc.perform(get(URL).param("year", "2026").param("managerIdList", "invalid"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));

        verifyNoInteractions(mapper);
    }
}
