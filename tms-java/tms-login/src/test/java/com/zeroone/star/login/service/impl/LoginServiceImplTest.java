package com.zeroone.star.login.service.impl;

import com.zeroone.star.login.entity.enterprise.Enterprise;
import com.zeroone.star.login.mapper.EnterpriseMapper;
import com.zeroone.star.login.service.ICaptchaService;
import com.zeroone.star.login.service.IMenuService;
import com.zeroone.star.login.service.OauthService;
import com.zeroone.star.project.components.cache.UserInfoCache;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.enums.login.LoginUserType;
import com.zeroone.star.project.dto.login.LoginDTO;
import com.zeroone.star.project.dto.login.Oauth2TokenDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.LoginEnterpriseVO;
import com.zeroone.star.project.vo.login.MenuTreeVO;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.InjectMocks;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.util.MultiValueMap;

import java.util.List;
import java.util.Map;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

@ExtendWith(MockitoExtension.class)
class LoginServiceImplTest {

    @Mock
    private UserHolder userHolder;
    @Mock
    private IMenuService menuService;
    @Mock
    private UserInfoCache userInfoCache;
    @Mock
    private OauthService oauthService;
    @Mock
    private ICaptchaService captchaService;
    @Mock
    private EnterpriseMapper enterpriseMapper;

    @InjectMocks
    private LoginServiceImpl loginService;

    @BeforeEach
    void setUp() {
        ReflectionTestUtils.setField(loginService, "pcClientId", "tms-pc");
        ReflectionTestUtils.setField(loginService, "pcClientSecret", "tms-pc-local-secret");
        ReflectionTestUtils.setField(loginService, "captchaVerifyEnabled", true);
    }

    @Test
    void shouldVerifyCaptchaAndConvertOauthToken() {
        when(captchaService.verifyAndConsume("captcha-uuid", "1234")).thenReturn(true);
        when(oauthService.postAccessToken(any())).thenReturn(Map.of(
                "access_token", "access-token",
                "refresh_token", "refresh-token",
                "expires_in", 35999
        ));

        JsonVO<Oauth2TokenDTO> result = loginService.authLogin(loginDTO());

        assertEquals(10000, result.getCode());
        assertEquals("access-token", result.getData().getToken());
        assertEquals("refresh-token", result.getData().getRefreshToken());
        assertEquals("Bearer ", result.getData().getTokenHead());
        assertEquals(35999, result.getData().getExpiresIn());

        @SuppressWarnings("unchecked")
        ArgumentCaptor<MultiValueMap<String, String>> captor = ArgumentCaptor.forClass(MultiValueMap.class);
        verify(oauthService).postAccessToken(captor.capture());
        MultiValueMap<String, String> parameters = captor.getValue();
        assertEquals("password", parameters.getFirst("grant_type"));
        assertEquals("tms-pc", parameters.getFirst("client_id"));
        assertEquals("tms-pc-local-secret", parameters.getFirst("client_secret"));
        assertEquals("admin", parameters.getFirst("username"));
        assertEquals("1", parameters.getFirst("enterprise_id"));
    }

    @Test
    void shouldRejectInvalidCaptchaBeforeCallingOauth2() {
        when(captchaService.verifyAndConsume("captcha-uuid", "1234")).thenReturn(false);

        JsonVO<Oauth2TokenDTO> result = loginService.authLogin(loginDTO());

        assertEquals(401, result.getCode());
        assertEquals("图形验证码错误或已过期", result.getMessage());
        verify(oauthService, never()).postAccessToken(any());
    }

    @Test
    void shouldSkipCaptchaWhenStartupConfigurationDisablesIt() {
        ReflectionTestUtils.setField(loginService, "captchaVerifyEnabled", false);
        when(oauthService.postAccessToken(any())).thenReturn(Map.of("access_token", "access-token"));

        JsonVO<Oauth2TokenDTO> result = loginService.authLogin(loginDTO());

        assertEquals(10000, result.getCode());
        verify(captchaService, never()).verifyAndConsume(any(), any());
    }

    @Test
    void shouldReturnDriverCurrentUserWithoutEmployeePermissionLookup() {
        UserDTO driver = UserDTO.builder()
                .id("990001")
                .username("13800138000")
                .actualName("接口测试司机")
                .enterpriseId(1L)
                .userType(2)
                .roles(List.of("DRIVER"))
                .build();
        when(userHolder.getCurrentUser()).thenReturn(driver);

        JsonVO<com.zeroone.star.project.vo.login.LoginVO> result = loginService.getCurrUser();

        assertEquals(10000, result.getCode());
        assertEquals(LoginUserType.DRIVER, result.getData().getUserType());
        assertEquals(List.of(), result.getData().getPerms());
        verify(oauthService, never()).reloadUserPermsCache(any());
    }

    @Test
    void shouldReturnEnterpriseForLoginPage() {
        Enterprise enterprise = new Enterprise();
        enterprise.setEnterpriseId(1L);
        enterprise.setEnterpriseName("零壹物流");
        enterprise.setEnterpriseShortName("零运");
        enterprise.setDisabledFlag(0);
        enterprise.setDeletedFlag(0);
        when(enterpriseMapper.selectList(any())).thenReturn(List.of(enterprise));

        JsonVO<LoginEnterpriseVO> result = loginService.getLoginEnterprise("零壹物流");

        assertEquals(10000, result.getCode());
        assertNotNull(result.getData());
        assertEquals("零壹物流", result.getData().getEnterpriseName());
    }

    @Test
    void shouldRejectBlankEnterpriseName() {
        JsonVO<LoginEnterpriseVO> result = loginService.getLoginEnterprise("  ");

        assertEquals(9995, result.getCode());
        assertEquals("企业名称不能为空", result.getMessage());
        verify(enterpriseMapper, never()).selectList(any());
    }

    @Test
    void shouldScopeMenusToCurrentEnterprise() {
        UserDTO employee = UserDTO.builder()
                .id("10")
                .username("admin")
                .enterpriseId(1L)
                .userType(1)
                .roles(List.of("sales_role"))
                .build();
        when(userHolder.getCurrentUser()).thenReturn(employee);
        when(menuService.listMenuByRoleCodes(List.of("sales_role"), 1L)).thenReturn(List.<MenuTreeVO>of());

        JsonVO<List<MenuTreeVO>> result = loginService.getMenus();

        assertEquals(10000, result.getCode());
        verify(menuService).listMenuByRoleCodes(List.of("sales_role"), 1L);
    }

    @Test
    void shouldRejectLogoutWhenOauthRevokeFallsBack() {
        when(userHolder.getCurrentToken()).thenReturn("access-token");
        when(oauthService.revokeToken(any())).thenReturn(Map.of(OauthService.ERROR_KEY, "unavailable"));

        JsonVO<String> result = loginService.logout();

        assertEquals(9998, result.getCode());
        assertEquals("退出失败，请稍后重试", result.getMessage());
        verify(userInfoCache, never()).remCurrentUserInfoCache();
    }

    private LoginDTO loginDTO() {
        LoginDTO dto = new LoginDTO();
        dto.setEnterpriseId(1L);
        dto.setUsername("admin");
        dto.setPassword("123456");
        dto.setCaptchaUuid("captcha-uuid");
        dto.setCaptchaCode("1234");
        return dto;
    }
}
