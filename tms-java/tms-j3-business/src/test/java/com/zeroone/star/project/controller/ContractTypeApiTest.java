package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.j3.contracttype.ContractTypeAddDTO;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.service.IContractTypeService;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.test.autoconfigure.web.servlet.WebMvcTest;
import org.springframework.dao.DataAccessResourceFailureException;
import org.springframework.http.MediaType;
import org.springframework.test.context.bean.override.mockito.MockitoBean;
import org.springframework.test.web.servlet.MockMvc;

import static org.hamcrest.Matchers.containsString;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.verifyNoInteractions;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.delete;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.put;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

@WebMvcTest(controllers = ContractTypeController.class, properties = "spring.config.name=test-application")
class ContractTypeApiTest {

    private static final String BASE = "/contract-type";
    private static final String ADD_REQUEST = """
            {"name":"%s","seq":1,"remark":"%s","templateId":1}
            """;

    @Autowired
    private MockMvc mockMvc;

    @MockitoBean
    private IContractTypeService service;

    @ParameterizedTest
    @CsvSource({"1,0", "100,1000"})
    void acceptsValidTextLengthBoundaries(int nameLength, int remarkLength) throws Exception {
        when(service.saveContractType(any(ContractTypeAddDTO.class))).thenReturn(42L);

        mockMvc.perform(post(BASE + "/add-contract-type")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(ADD_REQUEST.formatted("a".repeat(nameLength), "b".repeat(remarkLength))))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.SUCCESS.getCode()))
                .andExpect(jsonPath("$.data").value(42));
    }

    @ParameterizedTest
    @CsvSource({"0,0,name", "101,0,name", "1,1001,remark"})
    void rejectsInvalidTextLengthBoundaries(int nameLength, int remarkLength, String field) throws Exception {
        mockMvc.perform(post(BASE + "/add-contract-type")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(ADD_REQUEST.formatted("a".repeat(nameLength), "b".repeat(remarkLength))))
                .andExpect(status().isBadRequest())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()))
                .andExpect(jsonPath("$.message").value(containsString("[" + field + "]")));

        verifyNoInteractions(service);
    }

    @ParameterizedTest
    @CsvSource({"pageIndex,0", "pageSize,-1", "pageSize,abc", "createTimeBegin,not-a-date"})
    void rejectsInvalidQueryParameters(String parameter, String value) throws Exception {
        mockMvc.perform(get(BASE + "/query-list").param(parameter, value))
                .andExpect(status().isBadRequest())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()))
                .andExpect(jsonPath("$.message").value(containsString("[" + parameter + "]")));

        verifyNoInteractions(service);
    }

    @Test
    void rejectsReversedDateRange() throws Exception {
        mockMvc.perform(get(BASE + "/query-list")
                        .param("createTimeBegin", "2026-01-16")
                        .param("createTimeEnd", "2026-01-15"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.FAIL.getCode()))
                .andExpect(jsonPath("$.message").value("开始日期不能晚于结束日期"));

        verifyNoInteractions(service);
    }

    @Test
    void rejectsUnsupportedTemplateType() throws Exception {
        mockMvc.perform(get(BASE + "/query-list").param("templateType", "0"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.FAIL.getCode()))
                .andExpect(jsonPath("$.message").value("合同模板类型不合法"));

        verifyNoInteractions(service);
    }

    @Test
    void rejectsInvalidUpdateId() throws Exception {
        mockMvc.perform(put(BASE + "/modify-contract-type")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {"contractTypeId":0,"name":"test","seq":1,"templateId":1}
                                """))
                .andExpect(status().isBadRequest())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()))
                .andExpect(jsonPath("$.message").value(containsString("[contractTypeId]")));

        verifyNoInteractions(service);
    }

    @Test
    void returnsJsonForMalformedRequestBody() throws Exception {
        mockMvc.perform(post(BASE + "/add-contract-type")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("{"))
                .andExpect(status().isBadRequest())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));

        verifyNoInteractions(service);
    }

    @Test
    void returnsJsonForMissingOrMalformedDeleteIds() throws Exception {
        mockMvc.perform(delete(BASE + "/remove-contract-type"))
                .andExpect(status().isBadRequest())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));
        mockMvc.perform(delete(BASE + "/remove-contract-type").param("ids", "1,abc"))
                .andExpect(status().isBadRequest())
                .andExpect(jsonPath("$.code").value(ResultStatus.PARAMS_INVALID.getCode()));

        verifyNoInteractions(service);
    }

    @Test
    void preservesBusinessErrorMessage() throws Exception {
        when(service.updateContractType(any(ContractTypeDTO.class)))
                .thenThrow(new IllegalArgumentException("合同类型不存在或已被删除"));

        mockMvc.perform(put(BASE + "/modify-contract-type")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {"contractTypeId":42,"name":"test","seq":1,"templateId":1}
                                """))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(ResultStatus.FAIL.getCode()))
                .andExpect(jsonPath("$.message").value("合同类型不存在或已被删除"));
    }

    @Test
    void returnsGenericJsonResponseForDatabaseFailure() throws Exception {
        when(service.listContractTypeNames())
                .thenThrow(new DataAccessResourceFailureException("database connection details"));

        mockMvc.perform(get(BASE + "/query-names"))
                .andExpect(status().isInternalServerError())
                .andExpect(jsonPath("$.code").value(ResultStatus.SERVER_ERROR.getCode()))
                .andExpect(jsonPath("$.message").value(ResultStatus.SERVER_ERROR.getMessage()));
    }
}
