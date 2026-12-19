package com.zeroone.star.gateway.security;

import com.zeroone.cloud.starter.gateway.authorization.AuthorizationManager;
import com.zeroone.cloud.starter.gateway.properties.GatewayProperties;
import com.zeroone.cloud.starter.gateway.service.LoadResourcesData;
import jakarta.annotation.Resource;
import org.springframework.context.annotation.Primary;
import org.springframework.security.authorization.AuthorizationDecision;
import org.springframework.security.authorization.AuthorizationResult;
import org.springframework.security.core.Authentication;
import org.springframework.security.core.GrantedAuthority;
import org.springframework.security.web.server.authorization.AuthorizationContext;
import org.springframework.stereotype.Component;
import reactor.core.publisher.Mono;

import java.util.ArrayList;
import java.util.List;

/**
 * J1 网关鉴权器。
 *
 * <p>当前数据库没有“接口 URL - 角色”配置表，框架默认鉴权器在映射缺失时会把所有登录用户
 * 都判为无权访问。这里保留映射存在时的角色校验；映射尚未配置时退化为仅要求登录，
 * 租户和数据权限继续由各业务服务依据 JWT 中的企业信息隔离。</p>
 */
@Primary
@Component
public class J1AuthorizationManager extends AuthorizationManager {

    @Resource
    private LoadResourcesData loadResourcesData;

    @Resource
    private GatewayProperties properties;

    @Override
    public Mono<AuthorizationResult> authorize(Mono<Authentication> authentication,
                                               AuthorizationContext context) {
        if (!properties.isOpenAuthorization()) {
            return Mono.just(new AuthorizationDecision(true));
        }

        String path = context.getExchange().getRequest().getURI().getPath();
        List<String> requiredAuthorities = loadRequiredAuthorities(path);
        return authentication
                .filter(Authentication::isAuthenticated)
                .map(current -> new AuthorizationDecision(
                        requiredAuthorities.isEmpty() || hasRequiredAuthority(current, requiredAuthorities)))
                .defaultIfEmpty(new AuthorizationDecision(false))
                .cast(AuthorizationResult.class);
    }

    private List<String> loadRequiredAuthorities(String path) {
        List<String> authorities = load(path);
        if (!authorities.isEmpty()) {
            return authorities;
        }

        String currentPath = path;
        int lastSlash = currentPath.lastIndexOf('/');
        while (lastSlash > 0) {
            currentPath = currentPath.substring(0, lastSlash);
            authorities = load(currentPath + "/**");
            if (!authorities.isEmpty()) {
                return authorities;
            }
            lastSlash = currentPath.lastIndexOf('/');
        }
        return List.of();
    }

    private List<String> load(String path) {
        List<String> roles = loadResourcesData.loadRolesByUrlPath(path);
        if (roles == null || roles.isEmpty()) {
            return List.of();
        }
        List<String> authorities = new ArrayList<>(roles.size());
        for (String role : roles) {
            if (role != null && !role.isBlank()) {
                authorities.add(properties.getAuthorityPrefix() + role);
            }
        }
        return authorities;
    }

    private boolean hasRequiredAuthority(Authentication authentication, List<String> requiredAuthorities) {
        for (GrantedAuthority authority : authentication.getAuthorities()) {
            if (requiredAuthorities.contains(authority.getAuthority())) {
                return true;
            }
        }
        return false;
    }
}
