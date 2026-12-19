package com.zeroone.star.j9.transport.config;

import com.zeroone.star.project.vo.JsonVO;
import jakarta.servlet.http.HttpServletResponse;
import org.springframework.core.MethodParameter;
import org.springframework.http.MediaType;
import org.springframework.http.converter.HttpMessageConverter;
import org.springframework.http.server.ServerHttpRequest;
import org.springframework.http.server.ServerHttpResponse;
import org.springframework.http.server.ServletServerHttpResponse;
import org.springframework.web.bind.annotation.RestControllerAdvice;
import org.springframework.web.servlet.mvc.method.annotation.ResponseBodyAdvice;

/**
 * <p>
 * 描述：业务响应码 → HTTP 状态码统一映射
 * </p>
 * <p>
 * 前端联调反馈：业务失败时 HTTP 状态码也全是 200，只能靠 body 的 code 区分。
 * 本组件在响应序列化前，把 JsonVO 的业务码翻译成对应 HTTP 状态码，
 * 前端可直接用标准 HTTP 拦截器统一处理错误（body 结构保持不变，旧的按 code 判断依然兼容）。
 * </p>
 * <p>
 * 映射表（与前端约定的口径，如需调整只改 resolveHttpStatus 一个方法）：
 * <pre>
 *   10000 成功            → 200
 *   401   未登录/Token过期 → 401
 *   403   无权限           → 403
 *   9995  参数校验不通过    → 400
 *   9996  ContentType错误  → 415
 *   9997  功能未实现       → 501
 *   9994  服务器错误       → 500
 *   9998  服务器繁忙       → 503
 *   9999  业务规则拦截     → 400（客户端可修正的请求，如"此运单已创建过合同"）
 * </pre>
 * </p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j9 运输模块
 * @version 1.0.0
 */
@RestControllerAdvice
public class ResponseBodyStatusAdvice implements ResponseBodyAdvice<Object> {

    /** 成功业务码 */
    private static final int CODE_SUCCESS = 10000;

    /**
     * 对所有返回类型放行，实际过滤在 {@link #beforeBodyWrite} 中按 instanceof 判断——
     * 这样全局异常处理器（方法返回类型是 Object）抛出的 JsonVO 也能被映射到。
     */
    @Override
    public boolean supports(MethodParameter returnType, Class<? extends HttpMessageConverter<?>> converterType) {
        return true;
    }

    @Override
    public Object beforeBodyWrite(Object body, MethodParameter returnType, MediaType selectedContentType,
                                  Class<? extends HttpMessageConverter<?>> selectedConverterType,
                                  ServerHttpRequest request, ServerHttpResponse response) {
        if (body instanceof JsonVO<?> vo && vo.getCode() != null
                && response instanceof ServletServerHttpResponse servletResponse) {
            int httpStatus = resolveHttpStatus(vo.getCode());
            if (httpStatus != CODE_SUCCESS) {
                // setStatus 而非 sendError：保留 JsonVO 响应体，只改状态码
                HttpServletResponse servlet = servletResponse.getServletResponse();
                if (!servlet.isCommitted()) {
                    servlet.setStatus(httpStatus);
                }
            }
        }
        return body;
    }

    /**
     * 业务码 → HTTP 状态码映射，唯一的调整入口。
     */
    private int resolveHttpStatus(int code) {
        return switch (code) {
            case 401 -> HttpServletResponse.SC_UNAUTHORIZED;              // 未登录/Token过期
            case 403 -> HttpServletResponse.SC_FORBIDDEN;                  // 无权限
            case 9995 -> HttpServletResponse.SC_BAD_REQUEST;               // 参数校验不通过
            case 9996 -> HttpServletResponse.SC_UNSUPPORTED_MEDIA_TYPE;    // ContentType错误
            case 9997 -> HttpServletResponse.SC_NOT_IMPLEMENTED;           // 功能未实现
            case 9994 -> HttpServletResponse.SC_INTERNAL_SERVER_ERROR;     // 服务器错误
            case 9998 -> HttpServletResponse.SC_SERVICE_UNAVAILABLE;       // 服务器繁忙
            case 9999 -> HttpServletResponse.SC_BAD_REQUEST;               // 业务规则拦截
            default -> HttpServletResponse.SC_OK;                          // 10000 及未知码
        };
    }
}
