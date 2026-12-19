package com.zeroone.star.project.controller;

import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.project.service.CabinetService;
import com.zeroone.star.project.service.CustomsBrokerService;
import com.zeroone.star.project.service.IBusinessTypeService;
import com.zeroone.star.project.service.ICompanyService;
import com.zeroone.star.project.service.IContractTemplateService;
import com.zeroone.star.project.service.IContractTypeService;
import com.zeroone.star.project.service.ICostItemService;
import com.zeroone.star.project.service.IGoodsService;
import com.zeroone.star.project.service.IYardService;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.springdoc.core.configuration.SpringDocConfiguration;
import org.springdoc.core.properties.SpringDocConfigProperties;
import org.springdoc.webmvc.core.configuration.SpringDocWebMvcConfiguration;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.autoconfigure.ImportAutoConfiguration;
import org.springframework.boot.context.properties.EnableConfigurationProperties;
import org.springframework.boot.test.autoconfigure.web.servlet.AutoConfigureMockMvc;
import org.springframework.boot.test.autoconfigure.web.servlet.WebMvcTest;
import org.springframework.test.context.bean.override.mockito.MockitoBean;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.MvcResult;

import java.util.ArrayList;
import java.util.Iterator;
import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

/**
 * 校验全部业务资料接口生成的 OpenAPI 文档满足前后端交互要求：
 * 查询条件必须展开为独立参数（不能是 query 对象）、分页参数必须有默认值、
 * 请求体与响应必须带示例值。
 */
@WebMvcTest(controllers = {
        BusinessTypeController.class,
        CabinetController.class,
        CompanyController.class,
        ContractTemplateController.class,
        ContractTypeController.class,
        CostItemController.class,
        CustomsBrokerController.class,
        GoodsController.class,
        YardController.class
}, properties = "spring.config.name=test-application")
@AutoConfigureMockMvc
@ImportAutoConfiguration({SpringDocConfiguration.class, SpringDocWebMvcConfiguration.class})
@EnableConfigurationProperties(SpringDocConfigProperties.class)
class AllApisOpenApiTest {

    private static JsonNode openApi;

    @Autowired
    private MockMvc mockMvc;

    @MockitoBean
    private IBusinessTypeService businessTypeService;

    @MockitoBean
    private IContractTemplateService contractTemplateService;

    @MockitoBean
    private ICostItemService costItemService;

    @MockitoBean
    private CabinetService cabinetService;

    @MockitoBean
    private ICompanyService companyService;

    @MockitoBean
    private CustomsBrokerService customsBrokerService;

    @MockitoBean
    private IContractTypeService contractTypeService;

    @MockitoBean
    private IGoodsService goodsService;

    @MockitoBean
    private IYardService yardService;

    @Autowired
    private ObjectMapper objectMapper;

    private JsonNode docs() throws Exception {
        if (openApi == null) {
            MvcResult result = mockMvc.perform(get("/v3/api-docs")).andExpect(status().isOk()).andReturn();
            openApi = objectMapper.readTree(result.getResponse().getContentAsByteArray());
        }
        return openApi;
    }

    @Test
    @DisplayName("查询条件展开为独立参数，且分页参数带默认值")
    void queryParametersAreFlattenedWithPageDefaults() throws Exception {
        JsonNode paths = docs().path("paths");
        List<String> listPaths = new ArrayList<>();
        paths.fieldNames().forEachRemaining(listPaths::add);

        assertThat(listPaths).isNotEmpty();
        for (String path : listPaths) {
            JsonNode operation = paths.path(path).path("get");
            if (operation.isMissingNode()) {
                continue;
            }
            for (JsonNode parameter : operation.path("parameters")) {
                assertThat(parameter.path("name").asText())
                        .as("接口 %s 的查询条件必须展开，不能出现 query 对象参数", path)
                        .isNotEqualTo("query");
            }
            if (!path.endsWith("query-list")) {
                continue;
            }
            JsonNode pageIndex = findParameter(operation.path("parameters"), "pageIndex");
            JsonNode pageSize = findParameter(operation.path("parameters"), "pageSize");
            assertThat(pageIndex.path("schema").path("default").asLong())
                    .as("接口 %s 的 pageIndex 默认值", path).isEqualTo(1L);
            assertThat(pageSize.path("schema").path("default").asLong())
                    .as("接口 %s 的 pageSize 默认值", path).isEqualTo(10L);
        }
    }

    @Test
    @DisplayName("新增/修改接口的请求体带示例值")
    void writeOperationsExposeRequestExamples() throws Exception {
        JsonNode paths = docs().path("paths");
        int checked = 0;
        for (Iterator<String> it = paths.fieldNames(); it.hasNext(); ) {
            String path = it.next();
            for (String method : List.of("post", "put")) {
                JsonNode operation = paths.path(path).path(method);
                if (operation.isMissingNode()) {
                    continue;
                }
                JsonNode content = operation.path("requestBody").path("content");
                JsonNode body = content.has("application/json") ? content.path("application/json") : content.elements().next();
                assertThat(body.path("examples").size())
                        .as("接口 %s %s 必须提供请求示例", method.toUpperCase(), path).isGreaterThan(0);
                checked++;
            }
        }
        assertThat(checked).as("应覆盖所有新增/修改接口").isGreaterThanOrEqualTo(16);
    }

    @Test
    @DisplayName("全部接口的响应带示例值")
    void allOperationsExposeResponseExamples() throws Exception {
        JsonNode paths = docs().path("paths");
        int checked = 0;
        for (Iterator<String> it = paths.fieldNames(); it.hasNext(); ) {
            String path = it.next();
            for (String method : List.of("get", "post", "put", "delete")) {
                JsonNode operation = paths.path(path).path(method);
                if (operation.isMissingNode()) {
                    continue;
                }
                JsonNode content = operation.path("responses").path("200").path("content");
                JsonNode body = content.has("application/json") ? content.path("application/json") : content.elements().next();
                assertThat(body.path("examples").size())
                        .as("接口 %s %s 必须提供响应示例", method.toUpperCase(), path).isGreaterThan(0);
                checked++;
            }
        }
        assertThat(checked).isGreaterThanOrEqualTo(38);
    }

    private JsonNode findParameter(JsonNode parameters, String name) {
        for (JsonNode parameter : parameters) {
            if (name.equals(parameter.path("name").asText())) {
                return parameter;
            }
        }
        throw new AssertionError("OpenAPI parameter not found: " + name);
    }
}
