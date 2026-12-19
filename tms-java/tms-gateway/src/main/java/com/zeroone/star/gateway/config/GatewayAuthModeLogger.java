package com.zeroone.star.gateway.config;

import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.boot.context.event.ApplicationReadyEvent;
import org.springframework.context.event.EventListener;
import org.springframework.stereotype.Component;

/**
 * 输出网关认证开关的最终状态，避免测试环境误以为鉴权仍然开启。
 */
@Slf4j
@Component
public class GatewayAuthModeLogger {

    @Value("${zo.cloud.starter.gateway.open-authorization:true}")
    private boolean openAuthorization;

    @EventListener(ApplicationReadyEvent.class)
    public void logAuthorizationMode() {
        if (openAuthorization) {
            log.info("网关认证校验已开启（GATEWAY_AUTH_ENABLED=true）");
            return;
        }
        log.warn("网关认证校验已关闭（GATEWAY_AUTH_ENABLED=false），仅允许在隔离测试环境使用");
    }
}
