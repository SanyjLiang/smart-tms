package com.zeroone.star.syslog.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.ol.OperatorLogAddDTO;
import com.zeroone.star.project.exception.GlobalExceptionHandler;
import com.zeroone.star.project.query.j2.sl.ol.OperatorLogQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogDetailVO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogVO;
import com.zeroone.star.syslog.service.IOperatorLogService;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.InjectMocks;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.http.MediaType;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;
import org.springframework.validation.beanvalidation.LocalValidatorFactoryBean;

import java.time.LocalDateTime;
import java.util.List;

import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

/**
 * <p>
 * 描述：OperatorLogController MockMvc 测试
 * </p>
 */
@ExtendWith(MockitoExtension.class)
class OperatorLogControllerTest {

    @Mock
    private IOperatorLogService operatorLogService;

    @InjectMocks
    private OperatorLogController controller;

    private MockMvc mockMvc;

    @BeforeEach
    void setUp() {
        LocalValidatorFactoryBean validator = new LocalValidatorFactoryBean();
        validator.afterPropertiesSet();
        mockMvc = MockMvcBuilders.standaloneSetup(controller)
                .setControllerAdvice(new GlobalExceptionHandler(JsonVO::create))
                .setValidator(validator)
                .build();
    }

    @Test
    void queryOperatorLogList_shouldReturnSuccess() throws Exception {
        OperatorLogVO vo = new OperatorLogVO();
        vo.setOperateLogId(35085L);
        vo.setOperateUserId(1009L);
        vo.setOperateUserName("王建国");
        vo.setModule("合同类型");
        vo.setUrl("/api/contract/type/save");
        vo.setSuccessFlag(1);
        vo.setCreateTime(LocalDateTime.of(2026, 10, 14, 8, 58, 2));

        PageDTO<OperatorLogVO> page = new PageDTO<>();
        page.setPageIndex(1L);
        page.setPageSize(10L);
        page.setTotal(1L);
        page.setPages(1L);
        page.setRows(List.of(vo));

        when(operatorLogService.listOperatorLogs(any(OperatorLogQuery.class))).thenReturn(page);

        mockMvc.perform(get("/operate-log/query-list")
                        .param("pageIndex", "1")
                        .param("pageSize", "10")
                        .param("keyword", "合同")
                        .param("startDate", "2026-10-01")
                        .param("endDate", "2026-10-31"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data.total").value(1))
                .andExpect(jsonPath("$.data.rows[0].operateLogId").value(35085))
                .andExpect(jsonPath("$.data.rows[0].operateUserName").value("王建国"));
    }

    @Test
    void queryOperatorLogList_whenDateRangeInvalid_shouldReturnParamsInvalid() throws Exception {
        mockMvc.perform(get("/operate-log/query-list")
                        .param("pageIndex", "1")
                        .param("pageSize", "10")
                        .param("startDate", "2026-11-01")
                        .param("endDate", "2026-10-31"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995))
                .andExpect(jsonPath("$.message").value("开始日期不能晚于结束日期"));

        verify(operatorLogService, never()).listOperatorLogs(any());
    }

    @Test
    void queryOperatorLogList_whenPageIndexInvalid_shouldReturnParamsInvalid() throws Exception {
        mockMvc.perform(get("/operate-log/query-list")
                        .param("pageIndex", "0")
                        .param("pageSize", "10"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995));

        verify(operatorLogService, never()).listOperatorLogs(any());
    }

    @Test
    void queryOperatorLogDetail_shouldReturnDetailOrFailOrParamsInvalid() throws Exception {
        OperatorLogDetailVO detail = new OperatorLogDetailVO();
        detail.setOperateLogId(35085L);
        detail.setOperateUserId(1009L);
        detail.setOperateUserName("王建国");
        detail.setEnterpriseId(1L);
        detail.setModule("合同类型");
        detail.setContent("新增合同类型：危险品运输合同");
        detail.setMethod("POST");
        detail.setSuccessFlag(1);

        when(operatorLogService.getOperatorLogDetail(35085L)).thenReturn(detail);
        when(operatorLogService.getOperatorLogDetail(99999L)).thenReturn(null);

        mockMvc.perform(get("/operate-log/query-detail").param("operateLogId", "35085"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data.operateLogId").value(35085))
                .andExpect(jsonPath("$.data.method").value("POST"));

        mockMvc.perform(get("/operate-log/query-detail").param("operateLogId", "99999"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9999))
                .andExpect(jsonPath("$.message").value("操作日志不存在"));

        mockMvc.perform(get("/operate-log/query-detail"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995));
    }

    @Test
    void addOperatorLog_shouldReturnIdOrValidationOrFail() throws Exception {
        when(operatorLogService.saveOperatorLog(any(OperatorLogAddDTO.class))).thenReturn(123456L);

        String validBody = """
                {
                  "operateUserId": 1002,
                  "operateUserName": "李敏",
                  "enterpriseId": 1,
                  "module": "合同类型",
                  "content": "新增合同类型：危险品运输合同",
                  "url": "/api/contract/type/save",
                  "method": "POST",
                  "successFlag": 1
                }
                """;

        mockMvc.perform(post("/operate-log/add")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(validBody))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data").value(123456));

        String invalidBody = """
                {
                  "operateUserId": 1002,
                  "operateUserName": "李敏",
                  "enterpriseId": 1,
                  "module": "",
                  "url": "/api/contract/type/save",
                  "successFlag": 2
                }
                """;

        mockMvc.perform(post("/operate-log/add")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(invalidBody))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9995));

        when(operatorLogService.saveOperatorLog(any(OperatorLogAddDTO.class))).thenReturn(null);

        mockMvc.perform(post("/operate-log/add")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(validBody))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(9999))
                .andExpect(jsonPath("$.message").value("新增操作日志失败"));
    }
}
