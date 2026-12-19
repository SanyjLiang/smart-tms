package com.zeroone.star.oauth2.service.impl.oauth2;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.zeroone.cloud.oauth2.entity.SecurityUser;
import com.zeroone.cloud.starter.oauth2.service.TokenGranterStrategy;
import com.zeroone.cloud.starter.oauth2.service.grant.AbstractCustomAuthenticationConverter;
import com.zeroone.cloud.starter.oauth2.service.grant.AbstractCustomAuthenticationProvider;
import com.zeroone.cloud.starter.oauth2.service.grant.CustomGrantAuthenticationToken;
import com.zeroone.star.oauth2.entity.Driver;
import com.zeroone.star.oauth2.mapper.DriverMapper;
import com.zeroone.star.oauth2.service.EnterpriseAccessService;
import com.zeroone.star.project.components.sms.aliyun.PnsComponent;
import com.zeroone.star.project.components.sms.aliyun.PnsResult;
import com.zeroone.star.project.constant.RedisConstant;
import jakarta.annotation.Resource;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.data.redis.core.StringRedisTemplate;
import org.springframework.security.authentication.AuthenticationProvider;
import org.springframework.security.authentication.UsernamePasswordAuthenticationToken;
import org.springframework.security.core.Authentication;
import org.springframework.security.oauth2.core.OAuth2AuthenticationException;
import org.springframework.security.oauth2.core.OAuth2Error;
import org.springframework.security.oauth2.core.OAuth2ErrorCodes;
import org.springframework.security.oauth2.core.OAuth2Token;
import org.springframework.security.oauth2.server.authorization.OAuth2AuthorizationService;
import org.springframework.security.oauth2.server.authorization.client.RegisteredClient;
import org.springframework.security.oauth2.server.authorization.token.OAuth2TokenGenerator;
import org.springframework.security.web.authentication.AuthenticationConverter;
import org.springframework.stereotype.Component;
import org.springframework.util.StringUtils;

import java.util.Collections;
import java.util.Map;

/**
 * 司机端短信验证码授权策略。
 *
 * <p>登录服务将企业编号、手机号、短信验证码透传到授权服务，本策略校验司机状态与验证码后签发令牌。</p>
 */
@Component
public class SmsCodeTokenGranterStrategy implements TokenGranterStrategy {

    private static final String GRANT_TYPE = "sms_code";

    @Resource
    private DriverMapper driverMapper;

    @Resource
    private PnsComponent pnsComponent;

    @Resource
    private EnterpriseAccessService enterpriseAccessService;

    @Resource
    private StringRedisTemplate redis;

    @Value("${login.captcha.sms-verify-enabled:true}")
    private boolean smsVerifyEnabled;

    @Value("${login.captcha.test-code:123456}")
    private String smsTestCode;

    @Override
    public String getGrantType() {
        return GRANT_TYPE;
    }

    @Override
    public AuthenticationConverter getConverter() {
        return new AbstractCustomAuthenticationConverter<CustomGrantAuthenticationToken>(GRANT_TYPE) {
            @Override
            protected CustomGrantAuthenticationToken createAuthentication(Authentication clientPrincipal,
                                                                          Map<String, Object> parameters) {
                return new CustomGrantAuthenticationToken(GRANT_TYPE, clientPrincipal, parameters);
            }
        };
    }

    @Override
    public AuthenticationProvider getProvider(OAuth2AuthorizationService authorizationService,
                                              OAuth2TokenGenerator<? extends OAuth2Token> tokenGenerator) {
        return new AbstractCustomAuthenticationProvider(authorizationService, tokenGenerator) {
            @Override
            protected Authentication authenticateUser(CustomGrantAuthenticationToken authentication,
                                                      RegisteredClient registeredClient) {
                String telephone = value(authentication, "username");
                String enterpriseId = value(authentication, "enterprise_id");
                String smsCode = value(authentication, "sms_code");
                if (!StringUtils.hasText(telephone) || !StringUtils.hasText(smsCode)) {
                    throw invalidGrant("手机号和验证码不能为空");
                }

                Driver driver = findValidDriver(enterpriseId, telephone);
                if (driver == null) {
                    throw invalidGrant("司机不存在或状态不可用");
                }

                String issuedKey = smsStateKey(RedisConstant.DRIVER_SMS_ISSUED_PREFIX,
                        driver.getEnterpriseId(), driver.getTelephone());
                if (!Boolean.TRUE.equals(redis.hasKey(issuedKey))) {
                    throw invalidGrant("请先获取短信验证码");
                }

                if (smsVerifyEnabled) {
                    PnsResult result = pnsComponent.checkVerifyCode(telephone, smsCode);
                    if (!PnsResult.OK_CODE.equals(result.getCode())
                            || !PnsResult.PASS_CODE.equals(result.getVerifyResult())) {
                        throw invalidGrant("短信验证码错误或已过期");
                    }
                } else if (!smsTestCode.equals(smsCode.trim())) {
                    throw invalidGrant("测试模式短信验证码错误");
                }

                redis.delete(issuedKey);
                SecurityUser user = SecurityUser.create(driver, telephone, "", Collections.singletonList("DRIVER"));
                return new UsernamePasswordAuthenticationToken(user, null, user.getAuthorities());
            }
        };
    }

    private Driver findValidDriver(String enterpriseId, String telephone) {
        Long enterpriseIdValue;
        try {
            enterpriseIdValue = StringUtils.hasText(enterpriseId) ? Long.valueOf(enterpriseId) : null;
        } catch (NumberFormatException e) {
            return null;
        }
        if (enterpriseIdValue == null || enterpriseAccessService.getActiveEnterprise(enterpriseIdValue) == null) {
            return null;
        }
        return driverMapper.selectOne(new LambdaQueryWrapper<Driver>()
                .eq(Driver::getEnterpriseId, enterpriseIdValue)
                .eq(Driver::getTelephone, telephone.trim())
                .eq(Driver::getStatus, 1)
                .eq(Driver::getAuditStatus, 2)
                .eq(Driver::getDeletedFlag, 0)
                .last("LIMIT 1"));
    }

    private String smsStateKey(String prefix, Long enterpriseId, String telephone) {
        return prefix + enterpriseId + ":" + telephone.trim();
    }

    private String value(CustomGrantAuthenticationToken authentication, String key) {
        Object value = authentication.getAdditionalParameters().get(key);
        return value == null ? null : value.toString();
    }

    private OAuth2AuthenticationException invalidGrant(String description) {
        return new OAuth2AuthenticationException(
                new OAuth2Error(OAuth2ErrorCodes.INVALID_GRANT, description, null));
    }
}
