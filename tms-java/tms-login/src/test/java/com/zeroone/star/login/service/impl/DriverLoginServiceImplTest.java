package com.zeroone.star.login.service.impl;

import com.zeroone.star.login.entity.driver.Driver;
import com.zeroone.star.login.entity.enterprise.Enterprise;
import com.zeroone.star.login.mapper.DriverMapper;
import com.zeroone.star.login.mapper.EnterpriseMapper;
import com.zeroone.star.login.service.OauthService;
import com.zeroone.star.project.components.cache.UserInfoCache;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.components.sms.aliyun.PnsComponent;
import com.zeroone.star.project.dto.login.DriverLoginCodeDTO;
import com.zeroone.star.project.dto.login.DriverLoginDTO;
import com.zeroone.star.project.dto.login.Oauth2TokenDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.SmsCodeVO;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.ArgumentCaptor;
import org.mockito.InjectMocks;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.data.redis.core.StringRedisTemplate;
import org.springframework.data.redis.core.ValueOperations;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.util.MultiValueMap;

import java.util.Map;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.lenient;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

@ExtendWith(MockitoExtension.class)
class DriverLoginServiceImplTest {

    @Mock
    private DriverMapper driverMapper;
    @Mock
    private PnsComponent pnsComponent;
    @Mock
    private EnterpriseMapper enterpriseMapper;
    @Mock
    private StringRedisTemplate redis;
    @Mock
    private ValueOperations<String, String> valueOperations;
    @Mock
    private OauthService oauthService;
    @Mock
    private UserHolder userHolder;
    @Mock
    private UserInfoCache userInfoCache;

    @InjectMocks
    private DriverLoginServiceImpl driverLoginService;

    @BeforeEach
    void setUp() {
        ReflectionTestUtils.setField(driverLoginService, "pcClientId", "tms-pc");
        ReflectionTestUtils.setField(driverLoginService, "pcClientSecret", "tms-pc-local-secret");
        ReflectionTestUtils.setField(driverLoginService, "smsVerifyEnabled", true);
        lenient().when(redis.opsForValue()).thenReturn(valueOperations);
        lenient().when(valueOperations.setIfAbsent(any(), any(), any(java.time.Duration.class))).thenReturn(true);
        lenient().when(enterpriseMapper.selectById(1L)).thenReturn(activeEnterprise());
    }

    @Test
    void shouldSkipSmsSendingWhenVerificationIsDisabled() {
        when(driverMapper.selectOne(any())).thenReturn(driver());
        ReflectionTestUtils.setField(driverLoginService, "smsVerifyEnabled", false);
        DriverLoginCodeDTO dto = new DriverLoginCodeDTO();
        dto.setEnterpriseId(1L);
        dto.setTelephone("13800138000");

        JsonVO<SmsCodeVO> result = driverLoginService.sendLoginCode(dto);

        assertEquals(10000, result.getCode());
        assertEquals(300, result.getData().getExpireSeconds());
        verify(pnsComponent, never()).sendVerifyCode(any(), any(), any(), any());
    }

    @Test
    void shouldForwardSmsGrantToOauth2() {
        when(oauthService.postAccessToken(any())).thenReturn(Map.of(
                "access_token", "driver-token",
                "expires_in", 35999
        ));
        DriverLoginDTO dto = new DriverLoginDTO();
        dto.setEnterpriseId(1L);
        dto.setTelephone("13800138000");
        dto.setSmsCode("123456");

        JsonVO<Oauth2TokenDTO> result = driverLoginService.driverLogin(dto);

        assertEquals(10000, result.getCode());
        assertEquals("driver-token", result.getData().getToken());
        @SuppressWarnings("unchecked")
        ArgumentCaptor<MultiValueMap<String, String>> captor = ArgumentCaptor.forClass(MultiValueMap.class);
        verify(oauthService).postAccessToken(captor.capture());
        assertEquals("sms_code", captor.getValue().getFirst("grant_type"));
        assertEquals("13800138000", captor.getValue().getFirst("username"));
        assertEquals("1", captor.getValue().getFirst("enterprise_id"));
        assertEquals("123456", captor.getValue().getFirst("sms_code"));
    }

    @Test
    void shouldRejectSendingCodeWhenEnterpriseIsDisabled() {
        Enterprise enterprise = activeEnterprise();
        enterprise.setDisabledFlag(1);
        when(enterpriseMapper.selectById(1L)).thenReturn(enterprise);
        DriverLoginCodeDTO dto = new DriverLoginCodeDTO();
        dto.setEnterpriseId(1L);
        dto.setTelephone("13800138000");

        JsonVO<SmsCodeVO> result = driverLoginService.sendLoginCode(dto);

        assertEquals(9995, result.getCode());
        assertEquals("企业不存在或不可用", result.getMessage());
        verify(driverMapper, never()).selectOne(any());
        verify(pnsComponent, never()).sendVerifyCode(any(), any(), any(), any());
    }

    @Test
    void shouldRejectResendWithinCooldownWindow() {
        when(driverMapper.selectOne(any())).thenReturn(driver());
        when(valueOperations.setIfAbsent(any(), any(), any(java.time.Duration.class))).thenReturn(false);
        DriverLoginCodeDTO dto = new DriverLoginCodeDTO();
        dto.setEnterpriseId(1L);
        dto.setTelephone("13800138000");

        JsonVO<SmsCodeVO> result = driverLoginService.sendLoginCode(dto);

        assertEquals(9999, result.getCode());
        verify(pnsComponent, never()).sendVerifyCode(any(), any(), any(), any());
    }

    @Test
    void shouldRevokeTokenAndClearCacheWhenDriverLogsOut() {
        when(userHolder.getCurrentToken()).thenReturn("driver-token");
        when(oauthService.revokeToken(any())).thenReturn(Map.of());

        JsonVO<String> result = driverLoginService.driverLogout();

        assertEquals(10000, result.getCode());
        verify(oauthService).revokeToken(any());
        verify(userInfoCache).remCurrentUserInfoCache();
    }

    private Driver driver() {
        Driver driver = new Driver();
        driver.setDriverId(20L);
        driver.setEnterpriseId(1L);
        driver.setDriverName("测试司机");
        driver.setTelephone("13800138000");
        driver.setStatus(1);
        driver.setAuditStatus(2);
        driver.setDeletedFlag(0);
        return driver;
    }

    private Enterprise activeEnterprise() {
        Enterprise enterprise = new Enterprise();
        enterprise.setEnterpriseId(1L);
        enterprise.setEnterpriseName("零壹物流");
        enterprise.setDisabledFlag(0);
        enterprise.setDeletedFlag(0);
        return enterprise;
    }
}
