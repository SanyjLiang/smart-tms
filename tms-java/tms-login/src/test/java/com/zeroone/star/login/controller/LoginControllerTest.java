package com.zeroone.star.login.controller;

import com.zeroone.star.login.mapper.EnterpriseMapper;
import com.zeroone.star.login.service.ICaptchaService;
import com.zeroone.star.login.service.IMenuService;
import com.zeroone.star.login.service.OauthService;
import com.zeroone.star.login.service.impl.LoginServiceImpl;
import com.zeroone.star.project.components.cache.UserInfoCache;
import com.zeroone.star.project.components.user.UserHolder;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.http.MediaType;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;

import java.util.Map;

import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

@ExtendWith(MockitoExtension.class)
class LoginControllerTest {

    @Mock
    private OauthService oauthService;
    @Mock
    private ICaptchaService captchaService;
    @Mock
    private UserHolder userHolder;
    @Mock
    private IMenuService menuService;
    @Mock
    private UserInfoCache userInfoCache;
    @Mock
    private EnterpriseMapper enterpriseMapper;

    private MockMvc mockMvc;

    @BeforeEach
    void setUp() {
        LoginServiceImpl loginService = new LoginServiceImpl();
        ReflectionTestUtils.setField(loginService, "oauthService", oauthService);
        ReflectionTestUtils.setField(loginService, "captchaService", captchaService);
        ReflectionTestUtils.setField(loginService, "userHolder", userHolder);
        ReflectionTestUtils.setField(loginService, "menuService", menuService);
        ReflectionTestUtils.setField(loginService, "userInfoCache", userInfoCache);
        ReflectionTestUtils.setField(loginService, "enterpriseMapper", enterpriseMapper);
        ReflectionTestUtils.setField(loginService, "pcClientId", "tms-pc");
        ReflectionTestUtils.setField(loginService, "pcClientSecret", "tms-pc-local-secret");
        ReflectionTestUtils.setField(loginService, "captchaVerifyEnabled", false);

        LoginController controller = new LoginController();
        ReflectionTestUtils.setField(controller, "loginService", loginService);
        mockMvc = MockMvcBuilders.standaloneSetup(controller).build();
    }

    @Test
    void shouldLoginThroughHttpInterfaceWithCaptchaDisabledForTest() throws Exception {
        when(oauthService.postAccessToken(any())).thenReturn(Map.of(
                "access_token", "interface-test-token",
                "refresh_token", "interface-test-refresh-token",
                "expires_in", 35999
        ));

        mockMvc.perform(post("/auth-login")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {"enterpriseId":1,"username":"admin","password":"123456"}
                                """))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data.token").value("interface-test-token"))
                .andExpect(jsonPath("$.data.tokenHead").value("Bearer "));
    }

    @Test
    void shouldQueryEnterpriseByRequiredName() throws Exception {
        com.zeroone.star.login.entity.enterprise.Enterprise enterprise =
                new com.zeroone.star.login.entity.enterprise.Enterprise();
        enterprise.setEnterpriseId(1L);
        enterprise.setEnterpriseName("零壹物流");
        when(enterpriseMapper.selectList(any())).thenReturn(java.util.List.of(enterprise));

        mockMvc.perform(get("/enterprise").param("enterpriseName", "零壹物流"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data.enterpriseId").value(1))
                .andExpect(jsonPath("$.data.enterpriseName").value("零壹物流"));
    }
}
