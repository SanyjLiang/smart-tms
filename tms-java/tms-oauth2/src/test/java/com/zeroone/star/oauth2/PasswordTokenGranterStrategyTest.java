package com.zeroone.star.oauth2;

import com.zeroone.cloud.oauth2.entity.SecurityUser;
import com.zeroone.cloud.starter.oauth2.service.grant.CustomGrantAuthenticationToken;
import com.zeroone.star.oauth2.config.Oauth2Properties;
import com.zeroone.star.oauth2.entity.User;
import com.zeroone.star.oauth2.entity.Enterprise;
import com.zeroone.star.oauth2.service.EnterpriseAccessService;
import com.zeroone.star.oauth2.service.impl.oauth2.LoadUserDetailServiceImpl;
import com.zeroone.star.oauth2.service.impl.oauth2.PasswordTokenGranterStrategy;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.security.authentication.AuthenticationProvider;
import org.springframework.security.core.Authentication;
import org.springframework.security.core.context.SecurityContextHolder;
import org.springframework.security.crypto.bcrypt.BCryptPasswordEncoder;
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

import java.time.Instant;
import java.util.List;
import java.util.Map;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.mock;
import static org.mockito.Mockito.lenient;
import static org.mockito.Mockito.when;

@ExtendWith(MockitoExtension.class)
class PasswordTokenGranterStrategyTest {

    private static final String GRANT_TYPE = "password";
    private static final String RAW_PASSWORD = "123456";

    @Mock
    private LoadUserDetailServiceImpl loadUserDetailService;
    @Mock
    private EnterpriseAccessService enterpriseAccessService;
    @Mock
    private OAuth2AuthorizationService authorizationService;
    @Mock
    private OAuth2TokenGenerator<OAuth2Token> tokenGenerator;

    private PasswordTokenGranterStrategy strategy;
    private Oauth2Properties properties;
    private AuthenticationProvider provider;
    private OAuth2ClientAuthenticationToken clientAuthentication;

    @BeforeEach
    void setUp() {
        properties = new Oauth2Properties();
        properties.setMgrId("tms-manager");

        strategy = new PasswordTokenGranterStrategy();
        ReflectionTestUtils.setField(strategy, "loadUserDetailService", loadUserDetailService);
        ReflectionTestUtils.setField(strategy, "oauth2Properties", properties);
        ReflectionTestUtils.setField(strategy, "enterpriseAccessService", enterpriseAccessService);
        Enterprise enterprise = new Enterprise();
        enterprise.setEnterpriseId(1L);
        enterprise.setEnterpriseName("零壹物流");
        enterprise.setDisabledFlag(0);
        enterprise.setDeletedFlag(0);
        lenient().when(enterpriseAccessService.getActiveEnterprise(1L)).thenReturn(enterprise);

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
    void shouldAuthenticateEmployeeWithCorrectPasswordAndEnterprise() {
        User employee = employee(1L);
        SecurityUser securityUser = SecurityUser.create(
                employee, "admin", "{bcrypt}" + new BCryptPasswordEncoder().encode(RAW_PASSWORD), List.of("sales_role"));
        when(loadUserDetailService.loadUserDetail("admin", "tms-manager", 1L)).thenReturn(securityUser);

        OAuth2Token generated = mock(OAuth2Token.class);
        when(generated.getTokenValue()).thenReturn("access-token");
        when(generated.getIssuedAt()).thenReturn(Instant.now());
        when(generated.getExpiresAt()).thenReturn(Instant.now().plusSeconds(3600));
        when(tokenGenerator.generate(any())).thenReturn(generated);

        Authentication result = provider.authenticate(token(Map.of(
                "username", "admin",
                "password", RAW_PASSWORD,
                "enterprise_id", "1"
        )));

        assertNotNull(result);
        OAuth2AccessTokenAuthenticationToken tokenResult = (OAuth2AccessTokenAuthenticationToken) result;
        assertEquals("access-token", tokenResult.getAccessToken().getTokenValue());
    }

    @Test
    void shouldRejectWrongPassword() {
        SecurityUser securityUser = SecurityUser.create(
                employee(1L), "admin", "{bcrypt}" + new BCryptPasswordEncoder().encode(RAW_PASSWORD), List.of());
        when(loadUserDetailService.loadUserDetail("admin", "tms-manager", 1L)).thenReturn(securityUser);

        OAuth2AuthenticationException exception = assertThrows(OAuth2AuthenticationException.class,
                () -> provider.authenticate(token(Map.of(
                        "username", "admin",
                        "password", "wrong",
                        "enterprise_id", "1"
                ))));

        assertEquals(OAuth2ErrorCodes.INVALID_GRANT, exception.getError().getErrorCode());
    }

    @Test
    void shouldRejectEmployeeFromAnotherEnterprise() {
        SecurityUser securityUser = SecurityUser.create(
                employee(2L), "admin", "{bcrypt}" + new BCryptPasswordEncoder().encode(RAW_PASSWORD), List.of());
        when(loadUserDetailService.loadUserDetail("admin", "tms-manager", 1L)).thenReturn(securityUser);

        OAuth2AuthenticationException exception = assertThrows(OAuth2AuthenticationException.class,
                () -> provider.authenticate(token(Map.of(
                        "username", "admin",
                        "password", RAW_PASSWORD,
                        "enterprise_id", "1"
                ))));

        assertEquals(OAuth2ErrorCodes.INVALID_GRANT, exception.getError().getErrorCode());
    }

    @Test
    void shouldRejectLoginWithoutEnterpriseId() {
        OAuth2AuthenticationException exception = assertThrows(OAuth2AuthenticationException.class,
                () -> provider.authenticate(token(Map.of(
                        "username", "admin",
                        "password", RAW_PASSWORD
                ))));

        assertEquals(OAuth2ErrorCodes.INVALID_GRANT, exception.getError().getErrorCode());
    }

    private CustomGrantAuthenticationToken token(Map<String, Object> parameters) {
        return new CustomGrantAuthenticationToken(GRANT_TYPE, clientAuthentication, parameters);
    }

    private User employee(Long enterpriseId) {
        User employee = new User();
        employee.setId(10L);
        employee.setUsername("admin");
        employee.setEnterpriseId(enterpriseId);
        employee.setActualName("零运");
        employee.setPhone("13700000001");
        employee.setGender(0);
        return employee;
    }
}
