package com.zeroone.star.login.controller;

import com.zeroone.star.login.service.ICaptchaService;
import com.zeroone.star.project.vo.login.CaptchaVO;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.http.MediaType;
import org.springframework.test.util.ReflectionTestUtils;
import org.springframework.test.web.servlet.MockMvc;
import org.springframework.test.web.servlet.setup.MockMvcBuilders;

import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.get;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

@ExtendWith(MockitoExtension.class)
class CaptchaControllerTest {

    @Mock
    private ICaptchaService captchaService;

    private MockMvc mockMvc;

    @BeforeEach
    void setUp() {
        CaptchaController controller = new CaptchaController(captchaService);
        mockMvc = MockMvcBuilders.standaloneSetup(controller).build();
    }

    @Test
    void shouldGenerateCaptcha() throws Exception {
        CaptchaVO vo = new CaptchaVO();
        vo.setUuid("captcha-uuid");
        vo.setImageBase64("data:image/png;base64,test");
        vo.setExpireSeconds(120);
        when(captchaService.generate()).thenReturn(vo);

        mockMvc.perform(get("/captcha"))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data.uuid").value("captcha-uuid"))
                .andExpect(jsonPath("$.data.expireSeconds").value(120));
    }

    @Test
    void shouldVerifyCaptcha() throws Exception {
        when(captchaService.verify("captcha-uuid", "1234")).thenReturn(true);

        mockMvc.perform(post("/captcha/verify")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content("""
                                {"uuid":"captcha-uuid","code":"1234"}
                                """))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.code").value(10000))
                .andExpect(jsonPath("$.data").value(true));
    }
}
