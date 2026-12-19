package com.zeroone.star.tmsShipper.entity.zzh;

import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import jakarta.servlet.http.HttpServletRequest;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Component;
import org.springframework.util.StringUtils;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;

import java.net.URLDecoder;
import java.nio.charset.StandardCharsets;

/**
 * <p>
 * 描述：j5-zzh 组自己的登录用户上下文工具。
 * </p>
 *
 * @author j5-zzh
 * @version 1.0.0
 */
@Component
@RequiredArgsConstructor
public class ZzhUserHolder {

    private final ObjectMapper objectMapper;

    /**
     * 从请求头 user 解析当前用户所属企业 ID。
     * user 头是网关把 JWT 解析后注入的 JSON，形如：
     * {"id":"10","sub":"张三","enterpriseId":1,"roles":["ROLE_ADMIN"]}
     * 经过 URL 编码。
     *
     * @return 企业 ID
     * @throws IllegalStateException 未登录或请求头里没有 enterpriseId
     */
    public Long getEnterpriseId() {
        JsonNode user = currentUserNode();
        JsonNode enterpriseIdNode = user.get("enterpriseId");
        if (enterpriseIdNode == null || enterpriseIdNode.isNull()) {
            throw new IllegalStateException("登录用户或企业信息缺失");
        }
        return enterpriseIdNode.asLong();
    }

    /**
     * 取当前用户 id（字符串），备用。
     */
    public String getUserId() {
        JsonNode user = currentUserNode();
        JsonNode idNode = user.has("id") ? user.get("id") : user.get("sub");
        return idNode == null || idNode.isNull() ? null : idNode.asText();
    }

    /**
     * 取当前用户名（user 头里的 sub 字段），备用。
     */
    public String getUsername() {
        JsonNode user = currentUserNode();
        JsonNode subNode = user.get("sub");
        return subNode == null || subNode.isNull() ? null : subNode.asText();
    }

    private JsonNode currentUserNode() {
        ServletRequestAttributes attrs =
                (ServletRequestAttributes) RequestContextHolder.getRequestAttributes();
        if (attrs == null) {
            throw new IllegalStateException("当前不在 Web 请求上下文中");
        }
        HttpServletRequest request = attrs.getRequest();
        String userHeader = request.getHeader("user");
        if (!StringUtils.hasText(userHeader)) {
            throw new IllegalStateException("登录用户或企业信息缺失");
        }
        try {
            String json = URLDecoder.decode(userHeader, StandardCharsets.UTF_8);
            JsonNode node = objectMapper.readTree(json);
            if (node == null || node.isNull()) {
                throw new IllegalStateException("登录用户或企业信息缺失");
            }
            return node;
        } catch (IllegalStateException e) {
            throw e;
        } catch (Exception e) {
            throw new IllegalStateException("解析登录用户信息失败", e);
        }
    }
}
