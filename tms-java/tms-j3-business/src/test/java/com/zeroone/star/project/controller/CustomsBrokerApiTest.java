package com.zeroone.star.project.controller;

import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerDTO;
import com.zeroone.star.project.service.CustomsBrokerService;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;
import org.mockito.Mockito;
import org.springdoc.core.configuration.SpringDocConfiguration;
import org.springdoc.core.properties.SpringDocConfigProperties;
import org.springdoc.webmvc.core.configuration.SpringDocWebMvcConfiguration;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.autoconfigure.ImportAutoConfiguration;
import org.springframework.boot.context.properties.EnableConfigurationProperties;
import org.springframework.boot.test.autoconfigure.web.servlet.AutoConfigureMockMvc;
import org.springframework.boot.test.autoconfigure.web.servlet.WebMvcTest;
import org.springframework.boot.test.context.TestConfiguration;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Import;
import org.springframework.context.annotation.Primary;
import org.springframework.http.MediaType;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.MvcResult;

import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.delete;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.put;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;
@WebMvcTest(controllers = CustomsBrokerController.class,
        properties = "spring.config.name=test-application")
@AutoConfigureMockMvc
@ImportAutoConfiguration({SpringDocConfiguration.class, SpringDocWebMvcConfiguration.class})
@EnableConfigurationProperties(SpringDocConfigProperties.class)
@Import(CustomsBrokerApiTest.MockConfig.class)
class CustomsBrokerApiTest {

    @TestConfiguration
    static class MockConfig {
        @Bean
        @Primary
        CustomsBrokerService customsBrokerService() {
            return Mockito.mock(CustomsBrokerService.class);
        }
    }

    @Autowired
    private MockMvc mockMvc;

    @Autowired
    private ObjectMapper objectMapper;

    @Autowired
    private CustomsBrokerService customsBrokerService;

    // ==================== modifyCustomsBroker 测试 ====================

    @Test
    @DisplayName("modifyCustomsBroker - 有效请求返回成功")
    void modifyCustomsBroker_ValidInput_ReturnsSuccess() throws Exception {
        // given
        CustomsBrokerDTO dto = buildValidDTO();
        when(customsBrokerService.modifyCustomsBroker(any(CustomsBrokerDTO.class))).thenReturn(1L);

        // when & then
        mockMvc.perform(put("/customs-broker/modify-customs-broker")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(objectMapper.writeValueAsString(dto)))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.message").value("操作成功"))
                .andExpect(jsonPath("$.data").value(1));
    }

    @Test
    @DisplayName("modifyCustomsBroker - customBrokerId 为 null 返回参数校验错误")
    void modifyCustomsBroker_IdIsNull_ReturnsBadRequest() throws Exception {
        // given: 不设置 customsBrokerId（即为 null）
        CustomsBrokerDTO dto = buildValidDTO();
        dto.setCustomsBrokerId(null);

        // when & then
        mockMvc.perform(put("/customs-broker/modify-customs-broker")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(objectMapper.writeValueAsString(dto)))
                .andExpect(status().isBadRequest());
    }

    @Test
    @DisplayName("modifyCustomsBroker - customBrokerId 为负数返回参数校验错误")
    void modifyCustomsBroker_NegativeId_ReturnsBadRequest() throws Exception {
        // given
        CustomsBrokerDTO dto = buildValidDTO();
        dto.setCustomsBrokerId(-1L);

        // when & then
        mockMvc.perform(put("/customs-broker/modify-customs-broker")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(objectMapper.writeValueAsString(dto)))
                .andExpect(status().isBadRequest());
    }

    @Test
    @DisplayName("modifyCustomsBroker - 报关行简称为空返回参数校验错误")
    void modifyCustomsBroker_ShortNameIsBlank_ReturnsBadRequest() throws Exception {
        // given
        CustomsBrokerDTO dto = buildValidDTO();
        dto.setCustomsBrokerShortName("");

        // when & then
        mockMvc.perform(put("/customs-broker/modify-customs-broker")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(objectMapper.writeValueAsString(dto)))
                .andExpect(status().isBadRequest());
    }

    @Test
    @DisplayName("modifyCustomsBroker - 报关行编号为空返回参数校验错误")
    void modifyCustomsBroker_CodeIsBlank_ReturnsBadRequest() throws Exception {
        // given
        CustomsBrokerDTO dto = buildValidDTO();
        dto.setCustomsBrokerCode("");

        // when & then
        mockMvc.perform(put("/customs-broker/modify-customs-broker")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(objectMapper.writeValueAsString(dto)))
                .andExpect(status().isBadRequest());
    }

    @Test
    @DisplayName("modifyCustomsBroker - 报关行简称超长返回参数校验错误")
    void modifyCustomsBroker_ShortNameExceedsMaxLength_ReturnsBadRequest() throws Exception {
        // given: 超过 255 个字符
        CustomsBrokerDTO dto = buildValidDTO();
        dto.setCustomsBrokerShortName("A".repeat(256));

        // when & then
        mockMvc.perform(put("/customs-broker/modify-customs-broker")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(objectMapper.writeValueAsString(dto)))
                .andExpect(status().isBadRequest());
    }

    @Test
    @DisplayName("modifyCustomsBroker - 报关行不存在时返回服务器错误")
    void modifyCustomsBroker_BrokerNotFound_ReturnsServerError() throws Exception {
        // given
        CustomsBrokerDTO dto = buildValidDTO();
        when(customsBrokerService.modifyCustomsBroker(any(CustomsBrokerDTO.class)))
                .thenThrow(new RuntimeException("报关行不存在"));

        // when & then
        mockMvc.perform(put("/customs-broker/modify-customs-broker")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(objectMapper.writeValueAsString(dto)))
                .andExpect(status().is5xxServerError());
    }

    @Test
    @DisplayName("modifyCustomsBroker - OpenAPI 文档包含请求/响应示例和正确的 schema")
    void modifyOpenApiDocs_HasCorrectSchema() throws Exception {
        MvcResult result = mockMvc.perform(get("/v3/api-docs"))
                .andExpect(status().isOk())
                .andReturn();
        JsonNode openApi = objectMapper.readTree(result.getResponse().getContentAsByteArray());

        JsonNode putOperation = openApi.path("paths")
                .path("/customs-broker/modify-customs-broker").path("put");
        assertThat(putOperation.isMissingNode())
                .as("PUT /customs-broker/modify-customs-broker 应存在于 OpenAPI 文档中")
                .isFalse();

        // 验证请求体有示例
        JsonNode requestBody = putOperation.path("requestBody").path("content").path("application/json");
        assertThat(requestBody.path("examples").size())
                .as("修改接口请求体必须提供示例")
                .isGreaterThan(0);

        // 验证响应有示例
        JsonNode response = putOperation.path("responses").path("200")
                .path("content").path("application/json");
        assertThat(response.path("examples").size())
                .as("修改接口响应必须提供示例")
                .isGreaterThan(0);

        // 验证 schema 中 customsBrokerId 有 minimum=1（来自 @Positive）
        JsonNode schemas = openApi.path("components").path("schemas");
        JsonNode dtoProps = schemas.path("CustomsBrokerDTO").path("properties");
        JsonNode idProp = dtoProps.path("customsBrokerId");
        assertThat(idProp.isMissingNode())
                .as("CustomsBrokerDTO schema 中应包含 customsBrokerId 字段")
                .isFalse();
        assertThat(idProp.path("minimum").asLong())
                .as("customsBrokerId 的 minimum 应为 1（来自 @Positive）")
                .isEqualTo(1L);
    }

    // ==================== removeCustomsBroker 测试 ====================

    @Test
    @DisplayName("removeCustomsBroker - 删除单个报关行返回成功")
    void removeCustomsBroker_SingleId_ReturnsSuccess() throws Exception {
        // given
        List<Long> ids = List.of(1L);
        when(customsBrokerService.removeCustomsBroker(ids)).thenReturn(ids);

        // when & then
        mockMvc.perform(delete("/customs-broker/remove-customs-broker")
                        .param("ids", "1"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.message").value("操作成功"))
                .andExpect(jsonPath("$.data").isArray())
                .andExpect(jsonPath("$.data[0]").value(1));
    }

    @Test
    @DisplayName("removeCustomsBroker - 批量删除多个报关行返回成功")
    void removeCustomsBroker_MultipleIds_ReturnsSuccess() throws Exception {
        // given
        List<Long> ids = List.of(1L, 2L, 3L);
        when(customsBrokerService.removeCustomsBroker(ids)).thenReturn(ids);

        // when & then
        mockMvc.perform(delete("/customs-broker/remove-customs-broker")
                        .param("ids", "1", "2", "3"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.message").value("操作成功"))
                .andExpect(jsonPath("$.data").isArray())
                .andExpect(jsonPath("$.data.length()").value(3))
                .andExpect(jsonPath("$.data[0]").value(1))
                .andExpect(jsonPath("$.data[1]").value(2))
                .andExpect(jsonPath("$.data[2]").value(3));
    }

    @Test
    @DisplayName("removeCustomsBroker - 缺少必填参数 ids 返回参数校验错误")
    void removeCustomsBroker_NoIds_ReturnsBadRequest() throws Exception {
        mockMvc.perform(delete("/customs-broker/remove-customs-broker"))
                .andExpect(status().isBadRequest());
    }

    @Test
    @DisplayName("removeCustomsBroker - OpenAPI 文档包含正确的参数和响应示例")
    void removeOpenApiDocs_HasCorrectSchema() throws Exception {
        MvcResult result = mockMvc.perform(get("/v3/api-docs"))
                .andExpect(status().isOk())
                .andReturn();
        JsonNode openApi = objectMapper.readTree(result.getResponse().getContentAsByteArray());

        JsonNode deleteOperation = openApi.path("paths")
                .path("/customs-broker/remove-customs-broker").path("delete");
        assertThat(deleteOperation.isMissingNode())
                .as("DELETE /customs-broker/remove-customs-broker 应存在于 OpenAPI 文档中")
                .isFalse();

        // 验证 ids 参数存在且为必填
        JsonNode parameters = deleteOperation.path("parameters");
        JsonNode idsParam = findParameter(parameters, "ids");
        assertThat(idsParam.path("required").asBoolean())
                .as("ids 参数应为必填")
                .isTrue();
        assertThat(idsParam.path("schema").path("type").asText())
                .as("ids 参数的 schema 类型应为 array")
                .isEqualTo("array");

        // 验证响应有示例
        JsonNode response = deleteOperation.path("responses").path("200")
                .path("content").path("application/json");
        assertThat(response.path("examples").size())
                .as("删除接口响应必须提供示例")
                .isGreaterThan(0);
    }

    // ==================== 辅助方法 ====================

    /**
     * 构建一个完整有效的 CustomsBrokerDTO 对象
     */
    private CustomsBrokerDTO buildValidDTO() {
        CustomsBrokerDTO dto = new CustomsBrokerDTO();
        dto.setCustomsBrokerId(1L);
        dto.setCustomsBrokerShortName("中外运报关");
        dto.setCustomsBrokerCode("SINOTRANS");
        dto.setCustomsBrokerName("中外运报关有限公司");
        dto.setProvince("310000");
        dto.setProvinceName("上海市");
        dto.setCity("310100");
        dto.setCityName("上海市");
        dto.setDistrict("310115");
        dto.setDistrictName("浦东新区");
        dto.setAddress("浦东新区机场大道100号");
        dto.setContact("李伟");
        dto.setContactPhone("021-58881234");
        dto.setRemark("空运报关业务");
        dto.setDisabledFlag(0);
        return dto;
    }

    /**
     * 在 parameters 数组中查找指定名称的参数节点
     */
    private JsonNode findParameter(JsonNode parameters, String name) {
        for (JsonNode parameter : parameters) {
            if (name.equals(parameter.path("name").asText())) {
                return parameter;
            }
        }
        throw new AssertionError("OpenAPI parameter not found: " + name);
    }
}