package com.zeroone.star.statistics.controller;

import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.statistics.service.*;
import com.zeroone.star.statistics.service.impl.MsMultiStatisticsConvertMapper;
import com.zeroone.star.statistics.service.impl.msCustomerGrossProfitMapper;
import com.zeroone.star.statistics.service.operation.ScheduleDayStatisticService;
import com.zeroone.star.statistics.service.waybill.WaybillProfitService;
import org.junit.jupiter.api.Test;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.SpringBootConfiguration;
import org.springframework.boot.autoconfigure.EnableAutoConfiguration;
import org.springframework.boot.autoconfigure.jdbc.DataSourceAutoConfiguration;
import org.springframework.boot.test.autoconfigure.web.servlet.AutoConfigureMockMvc;
import org.springframework.boot.test.context.SpringBootTest;
import org.springframework.context.annotation.Import;
import org.springframework.test.context.bean.override.mockito.MockitoBean;
import org.springframework.test.web.servlet.MockMvc;
import static org.junit.jupiter.api.Assertions.*;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

@SpringBootTest(classes = SalesStatisticsOpenApiTest.Application.class,
        properties = "spring.config.location=classpath:/sales-contract-test.properties")
@AutoConfigureMockMvc
@MockitoBean(types = {UserHolder.class, ExcelComponent.class, MultiStatisticsService.class,
        CustomerStatisticsService.class, CapitalFlowService.class, MsMultiStatisticsConvertMapper.class,
        CustomerServiceDayStatisticService.class, CustomerGrossProfitStatisticsService.class,
        msCustomerGrossProfitMapper.class, WaybillProfitService.class, ScheduleDayStatisticService.class,
        SalesStatisticsService.class, CustomerServiceCostService.class,
        SaleDayStatisticService.class, SaleAmountStatisticService.class})
class SalesStatisticsOpenApiTest {
    @SpringBootConfiguration
    @EnableAutoConfiguration(exclude = DataSourceAutoConfiguration.class)
    @Import(StatisticsController.class)
    static class Application { }

    @Autowired private MockMvc mvc;
    @Autowired private ObjectMapper json;

    @Test
    void generatedDocumentationMatchesGetBindingsAndBinaryExport() throws Exception {
        String text = mvc.perform(get("/v3/api-docs")).andExpect(status().isOk())
                .andReturn().getResponse().getContentAsString();
        var doc = json.readTree(text);
        var paths = doc.path("paths");
        for (String name : new String[]{"query-sales-target", "query-receive-amount", "export-receive-amount"}) {
            var route = paths.path("/statistics/sale/" + name);
            assertTrue(route.has("get"));
            assertFalse(route.has("post"));
            assertFalse(route.path("get").has("requestBody"));
        }
        var parameters = paths.path("/statistics/sale/query-receive-amount").path("get").path("parameters").toString();
        assertTrue(parameters.contains("filter.businessStartDate"));
        assertFalse(parameters.contains("enterpriseId"));
        var export = paths.path("/statistics/sale/export-receive-amount").path("get");
        assertTrue(export.path("responses").path("200").path("content")
                .has("application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"));
        assertFalse(export.path("parameters").toString().contains("pageIndex"));
        java.nio.file.Files.writeString(java.nio.file.Path.of("target/sales-statistics-openapi.json"),text);
    }
}
