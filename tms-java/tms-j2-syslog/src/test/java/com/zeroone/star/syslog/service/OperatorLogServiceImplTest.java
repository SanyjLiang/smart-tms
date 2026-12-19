package com.zeroone.star.syslog.service;

import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.metadata.TableInfoHelper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.ol.OperatorLogAddDTO;
import com.zeroone.star.project.query.j2.sl.ol.OperatorLogQuery;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogDetailVO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogVO;
import com.zeroone.star.syslog.entity.OperatorLog;
import com.zeroone.star.syslog.mapper.OperatorLogMapper;
import com.zeroone.star.syslog.service.impl.MsOperatorLogMapper;
import com.zeroone.star.syslog.service.impl.OperatorLogServiceImpl;
import org.apache.ibatis.builder.MapperBuilderAssistant;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeAll;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mapstruct.factory.Mappers;
import org.mockito.ArgumentCaptor;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.mock.web.MockHttpServletRequest;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.Collections;
import java.util.List;

import static org.junit.jupiter.api.Assertions.*;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.*;

/**
 * <p>
 * 描述：OperatorLogServiceImpl 单元测试
 * </p>
 */
@ExtendWith(MockitoExtension.class)
class OperatorLogServiceImplTest {

    @Mock
    private OperatorLogMapper operatorLogMapper;

    private OperatorLogServiceImpl service;

    @BeforeAll
    static void initMyBatisPlusCache() {
        if (TableInfoHelper.getTableInfo(OperatorLog.class) == null) {
            TableInfoHelper.initTableInfo(new MapperBuilderAssistant(new MybatisConfiguration(), ""), OperatorLog.class);
        }
    }

    @BeforeEach
    void setUp() {
        service = new OperatorLogServiceImpl();
        MsOperatorLogMapper msMapper = Mappers.getMapper(MsOperatorLogMapper.class);
        ReflectionTestUtils.setField(service, "baseMapper", operatorLogMapper);
        ReflectionTestUtils.setField(service, "msMapper", msMapper);
    }

    @AfterEach
    void tearDown() {
        RequestContextHolder.resetRequestAttributes();
    }

    @Test
    void listOperatorLogs_shouldReturnMappedPageAndFilterProperly() {
        OperatorLog record = new OperatorLog();
        record.setOperateLogId(35085L);
        record.setOperateUserId(1009L);
        record.setOperateUserName("王建国");
        record.setModule("合同类型");
        record.setUrl("/api/contract/type/save");
        record.setSuccessFlag(1);
        record.setCreateTime(LocalDateTime.of(2026, 10, 14, 8, 58, 2));

        Page<OperatorLog> mpResult = new Page<>(2, 10);
        mpResult.setTotal(11);
        mpResult.setPages(2);
        mpResult.setRecords(List.of(record));

        when(operatorLogMapper.selectPage(any(Page.class), any(LambdaQueryWrapper.class))).thenReturn(mpResult);

        OperatorLogQuery query = new OperatorLogQuery();
        query.setPageIndex(2);
        query.setPageSize(10);
        query.setKeyword(" 合同类型 ");
        query.setOperateUserName(" 王建国 ");
        query.setStartDate(LocalDate.of(2026, 10, 1));
        query.setEndDate(LocalDate.of(2026, 10, 31));

        PageDTO<OperatorLogVO> dto = service.listOperatorLogs(query);

        assertNotNull(dto);
        assertEquals(2L, dto.getPageIndex());
        assertEquals(10L, dto.getPageSize());
        assertEquals(11L, dto.getTotal());
        assertEquals(2L, dto.getPages());
        assertEquals(1, dto.getRows().size());

        OperatorLogVO vo = dto.getRows().get(0);
        assertEquals(35085L, vo.getOperateLogId());
        assertEquals(1009L, vo.getOperateUserId());
        assertEquals("王建国", vo.getOperateUserName());
        assertEquals("合同类型", vo.getModule());
        assertEquals("/api/contract/type/save", vo.getUrl());
        assertEquals(1, vo.getSuccessFlag());
        assertEquals(LocalDateTime.of(2026, 10, 14, 8, 58, 2), vo.getCreateTime());

        ArgumentCaptor<Page<OperatorLog>> pageCaptor = ArgumentCaptor.forClass(Page.class);
        ArgumentCaptor<LambdaQueryWrapper<OperatorLog>> wrapperCaptor = ArgumentCaptor.forClass(LambdaQueryWrapper.class);
        verify(operatorLogMapper).selectPage(pageCaptor.capture(), wrapperCaptor.capture());

        assertEquals(2L, pageCaptor.getValue().getCurrent());
        assertEquals(10L, pageCaptor.getValue().getSize());

        LambdaQueryWrapper<OperatorLog> wrapper = wrapperCaptor.getValue();
        String sqlSelect = wrapper.getSqlSelect();
        assertNotNull(sqlSelect);
        assertTrue(sqlSelect.contains("operate_log_id"));
        assertFalse(sqlSelect.contains("fail_reason"));
        assertFalse(sqlSelect.contains("user_agent"));

        String sqlSegment = wrapper.getSqlSegment();
        assertTrue(sqlSegment.contains("OR"));
        assertTrue(sqlSegment.contains("create_time >="));
        assertTrue(sqlSegment.contains("create_time <"));
        assertTrue(wrapper.getParamNameValuePairs().containsValue(LocalDateTime.of(2026, 10, 1, 0, 0)));
        assertTrue(wrapper.getParamNameValuePairs().containsValue(LocalDateTime.of(2026, 11, 1, 0, 0)));
    }

    @Test
    void listOperatorLogs_whenEmpty_shouldReturnEmptyListNotNull() {
        Page<OperatorLog> emptyPage = new Page<>(1, 10);
        emptyPage.setTotal(0);
        emptyPage.setPages(0);
        emptyPage.setRecords(Collections.emptyList());
        when(operatorLogMapper.selectPage(any(Page.class), any(LambdaQueryWrapper.class))).thenReturn(emptyPage);

        PageDTO<OperatorLogVO> dto = service.listOperatorLogs(new OperatorLogQuery());

        assertNotNull(dto);
        assertEquals(0L, dto.getTotal());
        assertNotNull(dto.getRows());
        assertTrue(dto.getRows().isEmpty());
    }

    @Test
    void getOperatorLogDetail_shouldMapAllFieldsOrReturnNull() {
        OperatorLog entity = new OperatorLog();
        entity.setOperateLogId(35085L);
        entity.setOperateUserId(1009L);
        entity.setOperateUserName("王建国");
        entity.setEnterpriseId(2L);
        entity.setModule("登录");
        entity.setContent("用户登录系统");
        entity.setUrl("/api/auth/login");
        entity.setMethod("POST");
        entity.setParam("{\"username\":\"wangjianguo\"}");
        entity.setSuccessFlag(0);
        entity.setFailReason("验证码错误");
        entity.setIp("223.88.45.102");
        entity.setUserAgent("Mozilla/5.0");
        LocalDateTime now = LocalDateTime.of(2026, 10, 14, 8, 58, 2);
        entity.setCreateTime(now);
        entity.setUpdateTime(now);

        when(operatorLogMapper.selectById(35085L)).thenReturn(entity);
        when(operatorLogMapper.selectById(99999L)).thenReturn(null);

        OperatorLogDetailVO detail = service.getOperatorLogDetail(35085L);
        assertNotNull(detail);
        assertEquals(35085L, detail.getOperateLogId());
        assertEquals(2L, detail.getEnterpriseId());
        assertEquals("用户登录系统", detail.getContent());
        assertEquals("POST", detail.getMethod());
        assertEquals("{\"username\":\"wangjianguo\"}", detail.getParam());
        assertEquals(0, detail.getSuccessFlag());
        assertEquals("验证码错误", detail.getFailReason());
        assertEquals("223.88.45.102", detail.getIp());
        assertEquals("Mozilla/5.0", detail.getUserAgent());
        assertEquals(now, detail.getCreateTime());
        assertEquals(now, detail.getUpdateTime());

        assertNull(service.getOperatorLogDetail(99999L));
        assertNull(service.getOperatorLogDetail(null));
        assertNull(service.getOperatorLogDetail(0L));
        verify(operatorLogMapper, never()).selectById(0L);
    }

    @Test
    void saveOperatorLog_shouldFillTimeAndRequestEnvAndReturnId() {
        MockHttpServletRequest request = new MockHttpServletRequest();
        request.addHeader("X-Forwarded-For", "203.0.113.10, 10.0.0.1");
        String longUa = "UA-" + "x".repeat(1200);
        request.addHeader("User-Agent", longUa);
        RequestContextHolder.setRequestAttributes(new ServletRequestAttributes(request));

        when(operatorLogMapper.insert(any(OperatorLog.class))).thenAnswer(invocation -> {
            OperatorLog arg = invocation.getArgument(0);
            arg.setOperateLogId(123456789L);
            return 1;
        });

        OperatorLogAddDTO dto = new OperatorLogAddDTO();
        dto.setOperateUserId(1002L);
        dto.setOperateUserName("李敏");
        dto.setEnterpriseId(1L);
        dto.setModule("合同类型");
        dto.setContent("新增合同类型：危险品运输合同");
        dto.setUrl("/api/contract/type/save");
        dto.setMethod("POST");
        dto.setSuccessFlag(1);

        Long id = service.saveOperatorLog(dto);
        assertEquals(123456789L, id);

        ArgumentCaptor<OperatorLog> captor = ArgumentCaptor.forClass(OperatorLog.class);
        verify(operatorLogMapper).insert(captor.capture());
        OperatorLog saved = captor.getValue();
        assertNotNull(saved.getCreateTime());
        assertNotNull(saved.getUpdateTime());
        assertEquals("203.0.113.10", saved.getIp());
        assertNotNull(saved.getUserAgent());
        assertEquals(1000, saved.getUserAgent().length());
    }

    @Test
    void saveOperatorLog_shouldKeepExplicitIpAndUaAndHandleFailure() {
        MockHttpServletRequest request = new MockHttpServletRequest();
        request.addHeader("X-Forwarded-For", "203.0.113.10");
        request.addHeader("User-Agent", "Request-UA");
        RequestContextHolder.setRequestAttributes(new ServletRequestAttributes(request));

        when(operatorLogMapper.insert(any(OperatorLog.class))).thenReturn(0);

        OperatorLogAddDTO dto = new OperatorLogAddDTO();
        dto.setOperateUserId(1002L);
        dto.setOperateUserName("李敏");
        dto.setEnterpriseId(1L);
        dto.setModule("合同类型");
        dto.setUrl("/api/contract/type/save");
        dto.setSuccessFlag(1);
        dto.setIp("192.168.1.103");
        dto.setUserAgent("Explicit-UA");

        Long id = service.saveOperatorLog(dto);
        assertNull(id);

        ArgumentCaptor<OperatorLog> captor = ArgumentCaptor.forClass(OperatorLog.class);
        verify(operatorLogMapper).insert(captor.capture());
        assertEquals("192.168.1.103", captor.getValue().getIp());
        assertEquals("Explicit-UA", captor.getValue().getUserAgent());
    }
}
