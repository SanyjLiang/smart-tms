package com.zeroone.star.oauth2;

import com.zeroone.cloud.starter.oauth2.service.grant.CustomGrantAuthenticationToken;
import com.zeroone.star.oauth2.entity.Driver;
import com.zeroone.star.oauth2.entity.Enterprise;
import com.zeroone.star.oauth2.mapper.DriverMapper;
import com.zeroone.star.oauth2.service.EnterpriseAccessService;
import com.zeroone.star.oauth2.service.impl.oauth2.SmsCodeTokenGranterStrategy;
import com.zeroone.star.project.components.sms.aliyun.PnsComponent;
import com.zeroone.star.project.components.sms.aliyun.PnsResult;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.security.authentication.AuthenticationProvider;
import org.springframework.security.core.Authentication;
import org.springframework.security.core.context.SecurityContextHolder;
import org.springframework.security.oauth2.core.AuthorizationGrantType;
import org.springframework.security.oauth2.core.ClientAuthenticationMethod;
import org.springframework.security.oauth2.core.OAuth2AuthenticationException;
import org.springframework.security.oauth2.core.OAuth2ErrorCodes;
import org.springframework.security.oauth2.core.OAuth2Token;
import org.springframework.security.oauth2.server.authorization.OAuth2AuthorizationService;
import org.springframework.security.oauth2.server.authorization.authentication.OAuth2AccessTokenAuthenticationToken;
import org.springframework.security.oauth2.server.authorization.authentication.OAuth2ClientAuthenticationToken;
import org.springframework.security.oauth2.server.authorization.client.RegisteredClient;
import org.springframework.security.oauth2.server.authorization.context.AuthorizationServerContext;
import org.springframework.security.oauth2.server.authorization.context.AuthorizationServerContextHolder;
import org.springframework.security.oauth2.server.authorization.token.OAuth2TokenGenerator;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.data.redis.core.StringRedisTemplate;

import java.time.Instant;
import java.util.Map;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.mock;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

@ExtendWith(MockitoExtension.class)
class SmsCodeTokenGranterStrategyTest {

    private static final String GRANT_TYPE = "sms_code";

    @Mock
    private DriverMapper driverMapper;
    @Mock
    private PnsComponent pnsComponent;
    @Mock
    private EnterpriseAccessService enterpriseAccessService;
    @Mock
    private StringRedisTemplate redis;
    @Mock
    private OAuth2AuthorizationService authorizationService;
    @Mock
    private OAuth2TokenGenerator<OAuth2Token> tokenGenerator;

    private SmsCodeTokenGranterStrategy strategy;
    private AuthenticationProvider provider;
    private OAuth2ClientAuthenticationToken clientAuthentication;

    @BeforeEach
    void setUp() {
        strategy = new SmsCodeTokenGranterStrategy();
        ReflectionTestUtils.setField(strategy, "driverMapper", driverMapper);
        ReflectionTestUtils.setField(strategy, "pnsComponent", pnsComponent);
        ReflectionTestUtils.setField(strategy, "enterpriseAccessService", enterpriseAccessService);
        ReflectionTestUtils.setField(strategy, "redis", redis);
        ReflectionTestUtils.setField(strategy, "smsVerifyEnabled", true);
        ReflectionTestUtils.setField(strategy, "smsTestCode", "123456");
        Enterprise enterprise = new Enterprise();
        enterprise.setEnterpriseId(1L);
        enterprise.setDisabledFlag(0);
        enterprise.setDeletedFlag(0);
        when(enterpriseAccessService.getActiveEnterprise(1L)).thenReturn(enterprise);
        when(redis.hasKey(any())).thenReturn(true);
        when(driverMapper.selectOne(any())).thenReturn(driver());

        RegisteredClient client = RegisteredClient.withId("pc-client")
                .clientId("tms-pc")
                .clientSecret("{noop}tms-pc-local-secret")
                .clientAuthenticationMethod(ClientAuthenticationMethod.CLIENT_SECRET_POST)
                .authorizationGrantType(new AuthorizationGrantType(GRANT_TYPE))
                .scope("profile")
                .build();
        clientAuthentication = new OAuth2ClientAuthenticationToken(
                client, ClientAuthenticationMethod.CLIENT_SECRET_POST, null);
        clientAuthentication.setAuthenticated(true);
        SecurityContextHolder.getContext().setAuthentication(clientAuthentication);
        AuthorizationServerContextHolder.setContext(mock(AuthorizationServerContext.class));
        provider = strategy.getProvider(authorizationService, tokenGenerator);
    }

    @AfterEach
    void tearDown() {
        SecurityContextHolder.clearContext();
        AuthorizationServerContextHolder.resetContext();
    }

    @Test
    void shouldAcceptFixedCodeWithoutCallingSmsProviderWhenDisabled() {
        ReflectionTestUtils.setField(strategy, "smsVerifyEnabled", false);
        OAuth2Token generated = mock(OAuth2Token.class);
        when(generated.getTokenValue()).thenReturn("driver-access-token");
        when(generated.getIssuedAt()).thenReturn(Instant.now());
        when(generated.getExpiresAt()).thenReturn(Instant.now().plusSeconds(3600));
        when(tokenGenerator.generate(any())).thenReturn(generated);

        Authentication result = provider.authenticate(token("123456"));

        assertNotNull(result);
        assertEquals("driver-access-token",
                ((OAuth2AccessTokenAuthenticationToken) result).getAccessToken().getTokenValue());
        verify(pnsComponent, never()).checkVerifyCode(any(), any());
    }

    @Test
    void shouldDelegateToSmsProviderWhenEnabled() {
        when(pnsComponent.checkVerifyCode("13800138000", "654321"))
                .thenReturn(PnsResult.builder().code(PnsResult.OK_CODE).verifyResult(PnsResult.PASS_CODE).build());
        OAuth2Token generated = mock(OAuth2Token.class);
        when(generated.getTokenValue()).thenReturn("driver-access-token");
        when(generated.getIssuedAt()).thenReturn(Instant.now());
        when(generated.getExpiresAt()).thenReturn(Instant.now().plusSeconds(3600));
        when(tokenGenerator.generate(any())).thenReturn(generated);

        Authentication result = provider.authenticate(token("654321"));

        assertNotNull(result);
        verify(pnsComponent).checkVerifyCode("13800138000", "654321");
    }

    @Test
    void shouldRejectNonFixedCodeWhenDisabled() {
        ReflectionTestUtils.setField(strategy, "smsVerifyEnabled", false);

        OAuth2AuthenticationException exception = assertThrows(OAuth2AuthenticationException.class,
                () -> provider.authenticate(token("000000")));

        assertEquals(OAuth2ErrorCodes.INVALID_GRANT, exception.getError().getErrorCode());
        verify(pnsComponent, never()).checkVerifyCode(any(), any());
    }

    @Test
    void shouldRejectCodeThatWasNotIssuedForEnterpriseAndPhone() {
        when(redis.hasKey(any())).thenReturn(false);

        OAuth2AuthenticationException exception = assertThrows(OAuth2AuthenticationException.class,
                () -> provider.authenticate(token("123456")));

        assertEquals(OAuth2ErrorCodes.INVALID_GRANT, exception.getError().getErrorCode());
        verify(pnsComponent, never()).checkVerifyCode(any(), any());
    }

    private CustomGrantAuthenticationToken token(String smsCode) {
        return new CustomGrantAuthenticationToken(GRANT_TYPE, clientAuthentication, Map.of(
                "username", "13800138000",
                "enterprise_id", "1",
                "sms_code", smsCode
        ));
    }

    private Driver driver() {
        Driver driver = new Driver();
        driver.setDriverId(20L);
        driver.setEnterpriseId(1L);
        driver.setDriverName("测试司机");
        driver.setTelephone("13800138000");
        driver.setGender(1);
        driver.setStatus(1);
        driver.setAuditStatus(2);
        driver.setDeletedFlag(0);
        return driver;
    }
}
