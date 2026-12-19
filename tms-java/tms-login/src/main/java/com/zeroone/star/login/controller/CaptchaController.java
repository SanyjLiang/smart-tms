package com.zeroone.star.login.controller;

import com.zeroone.star.login.service.ICaptchaService;
import com.zeroone.star.project.dto.login.CaptchaVerifyDTO;
import com.zeroone.star.project.login.CaptchaApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.CaptchaVO;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.RestController;

/**
 * 登录图形验证码接口。
 */
@RestController
@RequiredArgsConstructor
public class CaptchaController implements CaptchaApis {

    private final ICaptchaService captchaService;

    @Override
    public JsonVO<CaptchaVO> generateCaptcha() {
        return JsonVO.success(captchaService.generate());
    }

    @Override
    public JsonVO<Boolean> verifyCaptcha(CaptchaVerifyDTO dto) {
        return JsonVO.success(captchaService.verify(dto.getUuid(), dto.getCode()));
    }
}
