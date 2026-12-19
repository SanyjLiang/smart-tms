package com.zeroone.star.statistics.controller;

import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j10.customer.CustomerMonthlyCountDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.j10.customer.CustomerOrderRowVO;
import com.zeroone.star.statistics.enums.CustomerOrderStatisticTypeEnum;
import com.zeroone.star.statistics.mapper.CustomerStatisticsMapper;
import com.zeroone.star.statistics.service.impl.CustomerStatisticsServiceImpl;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;

import java.util.List;

import static org.mockito.Mockito.mock;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.verifyNoInteractions;
import static org.mockito.Mockito.verifyNoMoreInteractions;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

/**
 * 客户下单统计(运单/订单) 测试类
 *
 * @author Jacobzp
 */
class CustomerOrderStatisticsTest {
    private static final String URL = "/statistics/customer/{type}/query";
    private static final long ENTERPRISE_ID = 77L;
    private static final int YEAR = 2026;

    private UserHolder userHolder;
    private CustomerStatisticsMapper mapper;
    private MockMvc mvc;

    @BeforeEach
    void setUp() {
        userHolder = mock(UserHolder.class);
        mapper = mock(CustomerStatisticsMapper.class);
        var service = new CustomerStatisticsServiceImpl(mapper);
        mvc = MockMvcBuilders.standaloneSetup(new StatisticsController(null, service, null, null, null, userHolder)).build();
    }

    /**
     * 测试：模拟查询第 2 页，验证统计类型由路由决定，企业 ID 取自登录用户，客户关键字中的通配符按字面匹配。
     */
    @ParameterizedTest
    @CsvSource({"orders, ORDER", "waybills, WAYBILL"})
    void usesRouteTypeAndReturnsCustomerPageWithFullTotals(String path, CustomerOrderStatisticTypeEnum type) throws Exception {
        logIn();
        String pattern = "%星球!_100!%!!%";
        var customer = new CustomerOrderRowVO();
        customer.setShipperId("9007199254740993");
        customer.setShortName("星球");
        customer.setMonthList(List.of(month("2026-03", 2)));
        when(mapper.countCustomerOrderShippers(ENTERPRISE_ID, pattern)).thenReturn(3L);
        when(mapper.queryCustomerOrderPage(ENTERPRISE_ID, YEAR, pattern, type, 1, 1)).thenReturn(List.of(customer));
        when(mapper.countCustomerOrderTotals(ENTERPRISE_ID, YEAR, pattern, type))
                .thenReturn(List.of(month("2026-03", 5), month("2026-12", 1)));

        mvc.perform(get(URL, path).param("year", "2026").param("keywords", "  星球_100%!  ")
                        .param("pageIndex", "2").param("pageSize", "1")
                        .param("statisticType", "ignored").param("enterpriseId", "99"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()))
                .andExpect(jsonPath("$.data.page.pageIndex").value(2))
                .andExpect(jsonPath("$.data.page.pageSize").value(1))
                .andExpect(jsonPath("$.data.page.total").value(3))
                .andExpect(jsonPath("$.data.page.pages").value(3))
                .andExpect(jsonPath("$.data.page.rows.length()").value(1))
                .andExpect(jsonPath("$.data.page.rows[0].shipperId").value("9007199254740993"))
                .andExpect(jsonPath("$.data.page.rows[0].shortName").value("星球"))
                .andExpect(jsonPath("$.data.page.rows[0].monthList.length()").value(12))
                .andExpect(jsonPath("$.data.page.rows[0].monthList[0].count").value(0))
                .andExpect(jsonPath("$.data.page.rows[0].monthList[2].month").value("2026-03"))
                .andExpect(jsonPath("$.data.page.rows[0].monthList[2].count").value(2))
                .andExpect(jsonPath("$.data.totalMonthList.length()").value(12))
                .andExpect(jsonPath("$.data.totalMonthList[2].count").value(5))
                .andExpect(jsonPath("$.data.totalMonthList[11].month").value("2026-12"))
                .andExpect(jsonPath("$.data.totalMonthList[11].count").value(1));

        verify(mapper).countCustomerOrderShippers(ENTERPRISE_ID, pattern);
        verify(mapper).queryCustomerOrderPage(ENTERPRISE_ID, YEAR, pattern, type, 1, 1);
        verify(mapper).countCustomerOrderTotals(ENTERPRISE_ID, YEAR, pattern, type);
    }

    /**
     * 测试：传入空白关键字并省略分页参数，验证接口按无名称筛选查询，并使用第 1 页、每页 10 条的默认值。
     */
    @ParameterizedTest
    @ValueSource(strings = {"orders", "waybills"})
    void returnsDefaultPageAndZeroTotalsWhenNoCustomerMatches(String path) throws Exception {
        logIn();

        var response = mvc.perform(get(URL, path).param("year", "2026").param("keywords", " "))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()))
                .andExpect(jsonPath("$.data.page.pageIndex").value(1))
                .andExpect(jsonPath("$.data.page.pageSize").value(10))
                .andExpect(jsonPath("$.data.page.total").value(0))
                .andExpect(jsonPath("$.data.page.pages").value(0))
                .andExpect(jsonPath("$.data.page.rows").isEmpty())
                .andExpect(jsonPath("$.data.totalMonthList.length()").value(12));
        for (int index = 0; index < 12; index++) {
            response.andExpect(jsonPath("$.data.totalMonthList[%d].count", index).value(0));
        }

        verify(mapper).countCustomerOrderShippers(ENTERPRISE_ID, null);
        verifyNoMoreInteractions(mapper);
    }

    /**
     * 测试：超出末页的页码会跳过当前页明细查询
     */
    @ParameterizedTest
    @CsvSource({"orders, ORDER", "waybills, WAYBILL"})
    void retainsTotalsWhenPageIsPastTheLastCustomer(String path, CustomerOrderStatisticTypeEnum type) throws Exception {
        logIn();
        when(mapper.countCustomerOrderShippers(ENTERPRISE_ID, null)).thenReturn(3L);
        when(mapper.countCustomerOrderTotals(ENTERPRISE_ID, YEAR, null, type)).thenReturn(List.of(month("2026-01", 4)));

        mvc.perform(get(URL, path).param("year", "2026").param("pageIndex", Long.toString(Long.MAX_VALUE))
                        .param("pageSize", "2"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.data.page.total").value(3))
                .andExpect(jsonPath("$.data.page.pages").value(2))
                .andExpect(jsonPath("$.data.page.rows").isEmpty())
                .andExpect(jsonPath("$.data.totalMonthList[0].count").value(4));

        verify(mapper).countCustomerOrderShippers(ENTERPRISE_ID, null);
        verify(mapper).countCustomerOrderTotals(ENTERPRISE_ID, YEAR, null, type);
        verifyNoMoreInteractions(mapper);
    }

    /**
     * 测试：验证未登录或登录上下文缺少企业 ID 时返回业务码 401，请求参数里的企业 ID 无法替代登录上下文；年份缺失、年份越界、页码或每页条数为 0 时返回 HTTP 400
     */
    @ParameterizedTest
    @ValueSource(strings = {"orders", "waybills"})
    void rejectsMissingEnterpriseAndInvalidQueryParameters(String path) throws Exception {
        mvc.perform(get(URL, path).param("year", "2026"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.UNAUTHORIZED.getCode()));

        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().id("1").build());
        mvc.perform(get(URL, path).param("year", "2026").param("enterpriseId", "77"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.UNAUTHORIZED.getCode()));

        logIn();
        mvc.perform(get(URL, path)).andExpect(status().isBadRequest());
        mvc.perform(get(URL, path).param("year", "10000")).andExpect(status().isBadRequest());
        mvc.perform(get(URL, path).param("year", "2026").param("pageIndex", "0")).andExpect(status().isBadRequest());
        mvc.perform(get(URL, path).param("year", "2026").param("pageSize", "0")).andExpect(status().isBadRequest());

        verifyNoInteractions(mapper);
    }

    private void logIn() {
        when(userHolder.getCurrentUser()).thenReturn(UserDTO.builder().enterpriseId(ENTERPRISE_ID).build());
    }

    private static CustomerMonthlyCountDTO month(String month, long count) {
        var monthlyCount = new CustomerMonthlyCountDTO();
        monthlyCount.setMonth(month);
        monthlyCount.setCount(count);
        return monthlyCount;
    }
}
