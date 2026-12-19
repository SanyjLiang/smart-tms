package com.zeroone.star.gateway.service.gateway;

import com.zeroone.cloud.starter.gateway.service.TokenExtendsValidate;
import com.zeroone.star.project.constant.RedisConstant;
import cn.hutool.json.JSONObject;
import com.nimbusds.jose.JWSObject;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.data.redis.core.RedisTemplate;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.text.ParseException;

/**
 * <p>
 * 描述：这里实现注销凭证校验处理
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Slf4j
@Service
public class TokenExtendsValidateImpl implements TokenExtendsValidate {
    @Resource
    private RedisTemplate<String, Object> redisTemplate;

    @Override
    public boolean isLogout(String token) {
        if (!redisTemplate.hasKey(RedisConstant.ACCESS_TOKEN_PREFIX + token)) {
            return true;
        }
        return isIssuedBeforePasswordChange(token);
    }

    /**
     * 拒绝改密前签发的旧访问令牌。
     */
    private boolean isIssuedBeforePasswordChange(String token) {
        try {
            JSONObject payload = new JSONObject(JWSObject.parse(token).getPayload().toString());
            Object userId = payload.get("id");
            Object userType = payload.get("userType");
            Object issuedAt = payload.get("iat");
            if (userId == null || userType == null || issuedAt == null) {
                return false;
            }
            Object invalidBefore = redisTemplate.opsForValue().get(
                    RedisConstant.PASSWORD_CHANGED_AT_PREFIX + userType + ":" + userId);
            if (invalidBefore == null || !StringUtils.hasText(invalidBefore.toString())) {
                return false;
            }
            return Long.parseLong(issuedAt.toString()) < Long.parseLong(invalidBefore.toString());
        } catch (ParseException | RuntimeException e) {
            log.warn("校验改密后旧令牌失败，按无效凭证处理: {}", e.getMessage());
            return true;
        }
    }
}
