package com.zeroone.star.project.controller;

import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.project.service.ICostItemService;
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

import static org.assertj.core.api.Assertions.assertThat;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

@WebMvcTest(controllers = CostItemController.class,
        properties = "spring.config.name=test-application")
@AutoConfigureMockMvc
@ImportAutoConfiguration({SpringDocConfiguration.class, SpringDocWebMvcConfiguration.class})
@EnableConfigurationProperties(SpringDocConfigProperties.class)
class CostItemOpenApiTest {

    @MockitoBean
    private ICostItemService costItemService;

    @Autowired
    private MockMvc mockMvc;

    @Autowired
    private ObjectMapper objectMapper;

    @Test
    void generatedOpenApiKeepsNumericQueryFiltersAndValidationBounds() throws Exception {
        MvcResult result = mockMvc.perform(get("/v3/api-docs"))
                .andExpect(status().isOk())
                .andReturn();
        JsonNode openApi = objectMapper.readTree(result.getResponse().getContentAsByteArray());

        JsonNode queryOperation = openApi.path("paths").path("/cost-item/query-list").path("get");
        JsonNode queryParameters = queryOperation.path("parameters");
        assertThat(findParameter(queryParameters, "pageIndex").path("schema").path("default").asLong())
                .isEqualTo(1L);
        assertThat(findParameter(queryParameters, "pageSize").path("schema").path("default").asLong())
                .isEqualTo(10L);
        assertThat(findParameter(queryParameters, "pageSize").path("schema").path("maximum").asLong())
                .isEqualTo(100L);
        assertThat(findParameter(queryParameters, "name").path("schema").path("maxLength").asInt())
                .isEqualTo(100);
        assertThat(findParameter(queryParameters, "type").path("schema").path("type").asText())
                .isEqualTo("integer");
        assertThat(findParameter(queryParameters, "type").path("schema").has("enum")).isFalse();
        assertThat(findParameter(queryParameters, "category").path("schema").has("enum")).isFalse();

        JsonNode addProperties = openApi.path("components").path("schemas")
                .path("CostItemAddDTO").path("properties");
        JsonNode modifyProperties = openApi.path("components").path("schemas")
                .path("CostItemDTO").path("properties");
        assertThat(addProperties.path("name").path("minLength").asInt()).isEqualTo(1);
        assertThat(modifyProperties.path("name").path("minLength").asInt()).isEqualTo(1);
        assertThat(addProperties.path("type").path("default").asInt()).isEqualTo(1);
        assertThat(addProperties.path("type").path("enum").get(0).isNumber()).isTrue();

        JsonNode deleteParameters = openApi.path("paths").path("/cost-item/remove-cost-item")
                .path("delete").path("parameters");
        assertThat(findParameter(deleteParameters, "ids").path("schema").path("maxItems").asInt())
                .isEqualTo(100);

        JsonNode queryResponse = queryOperation.path("responses").path("200")
                .path("content").path("application/json");
        assertThat(queryResponse.path("schema").isObject()).isTrue();
        assertThat(queryResponse.path("examples").size()).isEqualTo(1);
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
