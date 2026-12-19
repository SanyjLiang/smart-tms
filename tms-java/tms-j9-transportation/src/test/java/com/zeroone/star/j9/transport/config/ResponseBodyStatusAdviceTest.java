package com.zeroone.star.j9.transport.config;

import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.JsonVO;
import org.junit.jupiter.api.Test;
import org.springframework.http.MediaType;
import org.springframework.http.server.ServletServerHttpResponse;
import org.springframework.mock.web.MockHttpServletResponse;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertSame;

/**
 * ResponseBodyStatusAdvice 业务码→HTTP 状态码映射单元测试。
 */
class ResponseBodyStatusAdviceTest {

    private final ResponseBodyStatusAdvice advice = new ResponseBodyStatusAdvice();

    /** 组件不读取 request，直接传 null；仅验证响应状态码与响应体透传 */
    private int statusAfter(Object body) {
        MockHttpServletResponse mock = new MockHttpServletResponse();
        ServletServerHttpResponse resp = new ServletServerHttpResponse(mock);
        Object result = advice.beforeBodyWrite(body, null, MediaType.APPLICATION_JSON, null, null, resp);
        assertSame(body, result, "响应体应原样返回");
        return mock.getStatus();
    }

    @Test
    void successKeeps200() {
        assertEquals(200, statusAfter(JsonVO.success("ok")));
    }

    @Test
    void unauthorizedMaps401() {
        assertEquals(401, statusAfter(JsonVO.create(null, ResultStatus.UNAUTHORIZED)));
    }

    @Test
    void forbiddenMaps403() {
        assertEquals(403, statusAfter(JsonVO.create(null, ResultStatus.FORBIDDEN)));
    }

    @Test
    void paramsInvalidMaps400() {
        assertEquals(400, statusAfter(JsonVO.create("[routeType]不能为空", ResultStatus.PARAMS_INVALID)));
    }

    @Test
    void serverErrorMaps500() {
        assertEquals(500, statusAfter(JsonVO.create("boom", ResultStatus.SERVER_ERROR)));
    }

    @Test
    void serverBusyMaps503() {
        assertEquals(503, statusAfter(JsonVO.create(null, ResultStatus.SERVER_BUSY)));
    }

    @Test
    void businessFailMaps400() {
        assertEquals(400, statusAfter(JsonVO.create("此运单已创建过合同", ResultStatus.FAIL)));
    }

    @Test
    void contentTypeErrMaps415() {
        assertEquals(415, statusAfter(JsonVO.create(null, ResultStatus.CONTENT_TYPE_ERR)));
    }

    @Test
    void unimplMaps501() {
        assertEquals(501, statusAfter(JsonVO.create(null, ResultStatus.API_UN_IMPL)));
    }

    @Test
    void nullBodyIgnored() {
        MockHttpServletResponse mock = new MockHttpServletResponse();
        ServletServerHttpResponse resp = new ServletServerHttpResponse(mock);
        Object result = advice.beforeBodyWrite(null, null, MediaType.APPLICATION_JSON, null, null, resp);
        assertEquals(null, result);
        assertEquals(200, mock.getStatus());
    }

    @Test
    void nonJsonVoBodyIgnored() {
        MockHttpServletResponse mock = new MockHttpServletResponse();
        ServletServerHttpResponse resp = new ServletServerHttpResponse(mock);
        Object raw = "plain-string-body";
        Object result = advice.beforeBodyWrite(raw, null, MediaType.TEXT_PLAIN, null, null, resp);
        assertSame(raw, result, "非 JsonVO 响应体应原样透传");
        assertEquals(200, mock.getStatus());
    }
}
