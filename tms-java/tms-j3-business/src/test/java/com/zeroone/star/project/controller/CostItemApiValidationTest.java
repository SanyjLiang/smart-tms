package com.zeroone.star.project.controller;

import com.zeroone.star.project.exception.CostItemBusinessException;
import com.zeroone.star.project.service.ICostItemService;
import org.junit.jupiter.api.Test;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.test.autoconfigure.web.servlet.AutoConfigureMockMvc;
import org.springframework.boot.test.autoconfigure.web.servlet.WebMvcTest;
import org.springframework.http.MediaType;
import org.springframework.test.context.bean.override.mockito.MockitoBean;
import org.springframework.test.web.servlet.MockMvc;

import java.util.stream.IntStream;

import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.delete;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.put;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

@WebMvcTest(
        controllers = CostItemController.class,
        properties = "spring.config.name=test-application")
@AutoConfigureMockMvc
class CostItemApiValidationTest {

    @Autowired
    private MockMvc mockMvc;

    @MockitoBean
    private ICostItemService costItemService;

    @Test
    void queryRejectsNonPositivePageIndex() throws Exception {
        mockMvc.perform(get("/cost-item/query-list").param("pageIndex", "0"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("pageIndex")));
    }

    @Test
    void queryRejectsTooLargePageSize() throws Exception {
        mockMvc.perform(get("/cost-item/query-list").param("pageSize", "101"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("pageSize")));
    }

    @Test
    void deleteRejectsMissingIds() throws Exception {
        mockMvc.perform(delete("/cost-item/remove-cost-item"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("ids")));
    }

    @Test
    void addRejectsBlankName() throws Exception {
        mockMvc.perform(post("/cost-item/add-cost-item")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {
                                  "name": "   ",
                                  "seq": 1,
                                  "type": 1,
                                  "category": 1
                                }
                                """))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("name")));
    }

    @Test
    void modifyRejectsMissingIdentifier() throws Exception {
        mockMvc.perform(put("/cost-item/modify-cost-item")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {
                                  "name": "基础运费",
                                  "seq": 1,
                                  "type": 1,
                                  "category": 1
                                }
                                """))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("costItemId")));
    }

    @Test
    void businessErrorIsReturnedWithFailureCode() throws Exception {
        when(costItemService.addCostItem(any())).thenThrow(
                new CostItemBusinessException("同一类型和分类下费用项目名称已存在"));

        mockMvc.perform(post("/cost-item/add-cost-item")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {
                                  "name": "基础运费",
                                  "seq": 1,
                                  "type": 1,
                                  "category": 1
                                }
                                """))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9999))
                .andExpect(jsonPath("$.message").value(
                        "同一类型和分类下费用项目名称已存在"));
    }

    @Test
    void addRejectsUnsupportedCostTypeBeforeInvokingService() throws Exception {
        mockMvc.perform(post("/cost-item/add-cost-item")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {
                                  "name": "基础运费",
                                  "seq": 1,
                                  "type": 2,
                                  "category": 1
                                }
                                """))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("type")));
    }

    @Test
    void queryRejectsUnsupportedCostCategoryBeforeInvokingService() throws Exception {
        mockMvc.perform(get("/cost-item/query-list").param("category", "2"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("category")));
    }

    @Test
    void queryRejectsTooLongName() throws Exception {
        mockMvc.perform(get("/cost-item/query-list").param("name", "a".repeat(101)))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("name")));
    }

    @Test
    void deleteRejectsMoreThanMaximumBatchSize() throws Exception {
        String[] ids = IntStream.rangeClosed(1, 101)
                .mapToObj(String::valueOf)
                .toArray(String[]::new);

        mockMvc.perform(delete("/cost-item/remove-cost-item").param("ids", ids))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("ids")));
    }

    @Test
    void queryRejectsNonNumericType() throws Exception {
        mockMvc.perform(get("/cost-item/query-list").param("type", "abc"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("type")));
    }

    @Test
    void addRejectsMalformedJson() throws Exception {
        mockMvc.perform(post("/cost-item/add-cost-item")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("{"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value(org.hamcrest.Matchers.containsString("JSON")));
    }

    @Test
    void dataAccessErrorReturnsSafeServerError() throws Exception {
        when(costItemService.addCostItem(any())).thenThrow(
                new org.springframework.dao.DataAccessResourceFailureException("数据库连接失败"));

        mockMvc.perform(post("/cost-item/add-cost-item")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {
                                  "name": "基础运费",
                                  "seq": 1,
                                  "type": 1,
                                  "category": 1
                                }
                                """))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9994))
                .andExpect(jsonPath("$.message").value("服务器错误"));
    }

    @Test
    void unexpectedErrorDoesNotLeakInternalMessage() throws Exception {
        when(costItemService.addCostItem(any())).thenThrow(
                new IllegalStateException("内部实现细节"));

        mockMvc.perform(post("/cost-item/add-cost-item")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {
                                  "name": "基础运费",
                                  "seq": 1,
                                  "type": 1,
                                  "category": 1
                                }
                                """))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9994))
                .andExpect(jsonPath("$.message").value("服务器错误"));
    }
}
