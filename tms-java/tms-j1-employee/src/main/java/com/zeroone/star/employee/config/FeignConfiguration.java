package com.zeroone.star.employee.config;

import feign.RequestInterceptor;
import feign.RequestTemplate;
import jakarta.servlet.http.HttpServletRequest;
import org.springframework.context.annotation.Configuration;
import org.springframework.util.StringUtils;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;

/**
 * <p>
 * 描述：Feign 请求配置，负责传播认证与链路追踪请求头。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author gffish
 * @version 1.0.0
 */
@Configuration(proxyBeanMethods = false)
public class FeignConfiguration implements RequestInterceptor {

    private static final String AUTHORIZATION_HEADER = "Authorization";
    private static final String REQUEST_ID_HEADER = "X-Request-Id";

    @Override
    public void apply(RequestTemplate requestTemplate) {
        if (!(RequestContextHolder.getRequestAttributes() instanceof ServletRequestAttributes attributes)) {
            return;
        }

        HttpServletRequest request = attributes.getRequest();
        copyHeader(request, requestTemplate, AUTHORIZATION_HEADER);
        copyHeader(request, requestTemplate, REQUEST_ID_HEADER);
    }

    private void copyHeader(HttpServletRequest request, RequestTemplate requestTemplate, String headerName) {
        String value = request.getHeader(headerName);
        if (StringUtils.hasText(value)) {
            requestTemplate.header(headerName, value);
        }
    }
}
