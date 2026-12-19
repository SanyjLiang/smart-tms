package com.zeroone.star.project.login;

import com.zeroone.star.project.dto.login.CaptchaVerifyDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.CaptchaVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;

/**
 * 登录图形验证码接口。
 */
@Tag(name = "登录-图形验证码", description = "登录页图形验证码的获取与校验接口")
public interface CaptchaApis {

    /**
     * 获取图形验证码。
     *
     * @return 验证码唯一标识、图片Base64和有效期
     */
    @Operation(summary = "获取验证码", description = "生成登录页图形验证码，返回UUID、图片Base64和有效期")
    @ApiResponse(responseCode = "200", description = "验证码生成成功")
    @GetMapping("captcha")
    JsonVO<CaptchaVO> generateCaptcha();

    /**
     * 校验图形验证码。
     *
     * @param dto 验证码校验请求
     * @return 校验结果
     */
    @Operation(summary = "验证验证码", description = "根据UUID校验用户填写的图形验证码是否正确")
    @ApiResponse(responseCode = "200", description = "验证码校验完成")
    @PostMapping("captcha/verify")
    JsonVO<Boolean> verifyCaptcha(
            @Parameter(description = "验证码校验请求", required = true)
            @Valid @RequestBody CaptchaVerifyDTO dto);
}
