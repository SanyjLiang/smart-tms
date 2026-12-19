package com.zeroone.star.login.service.impl;

import com.zeroone.star.project.constant.RedisConstant;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.data.redis.core.StringRedisTemplate;
import org.springframework.data.redis.core.ValueOperations;

import java.time.Duration;

import static org.junit.jupiter.api.Assertions.assertTrue;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

@ExtendWith(MockitoExtension.class)
class CaptchaServiceImplTest {

    @Mock
    private StringRedisTemplate redis;
    @Mock
    private ValueOperations<String, String> valueOperations;

    private CaptchaServiceImpl captchaService;

    @BeforeEach
    void setUp() {
        when(redis.opsForValue()).thenReturn(valueOperations);
        captchaService = new CaptchaServiceImpl(redis);
    }

    @Test
    void shouldPreserveVerifiedCaptchaForFollowingLogin() {
        String uuid = "captcha-uuid";
        String code = "1234";
        when(valueOperations.getAndDelete("tms:login:captcha:" + uuid)).thenReturn(code);
        when(valueOperations.getAndDelete(RedisConstant.LOGIN_CAPTCHA_VERIFIED_PREFIX + uuid))
                .thenReturn(code);

        assertTrue(captchaService.verify(uuid, code));
        verify(valueOperations).set(RedisConstant.LOGIN_CAPTCHA_VERIFIED_PREFIX + uuid, code,
                Duration.ofSeconds(120));
        assertTrue(captchaService.verifyAndConsume(uuid, code));
    }
}
