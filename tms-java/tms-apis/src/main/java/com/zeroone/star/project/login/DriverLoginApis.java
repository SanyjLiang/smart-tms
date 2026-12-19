package com.zeroone.star.project.login;

import com.zeroone.star.project.dto.login.DriverLoginCodeDTO;
import com.zeroone.star.project.dto.login.DriverLoginDTO;
import com.zeroone.star.project.dto.login.Oauth2TokenDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.SmsCodeVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;

/**
 * 司机端登录接口。
 */
@Tag(name = "登录-司机端", description = "司机端短信验证码登录与退出接口")
public interface DriverLoginApis {

    /**
     * 获取司机登录短信验证码。
     *
     * @param dto 手机号和企业信息
     * @return 验证码有效期和重发间隔
     */
    @Operation(summary = "获取登录验证码", description = "向指定企业下已启用且审核通过的司机手机号发送登录短信验证码")
    @ApiResponses({
            @ApiResponse(responseCode = "200", description = "短信验证码发送完成"),
            @ApiResponse(responseCode = "400", description = "手机号或企业信息不合法")
    })
    @PostMapping("driver-login-code")
    JsonVO<SmsCodeVO> sendLoginCode(
            @Parameter(description = "司机登录验证码获取请求", required = true)
            @Valid @RequestBody DriverLoginCodeDTO dto);

    /**
     * 司机端验证码登录。
     *
     * @param dto 司机登录请求
     * @return OAuth2访问令牌
     */
    @Operation(summary = "司机登录", description = "使用企业ID、手机号和短信验证码完成司机身份认证并返回访问令牌")
    @ApiResponses({
            @ApiResponse(responseCode = "200", description = "登录请求处理完成"),
            @ApiResponse(responseCode = "401", description = "手机号或短信验证码错误")
    })
    @PostMapping("driver-login")
    JsonVO<Oauth2TokenDTO> driverLogin(
            @Parameter(description = "司机登录请求", required = true)
            @Valid @RequestBody DriverLoginDTO dto);

    /**
     * 司机端退出登录。
     *
     * @return 退出结果
     */
    @Operation(summary = "退出登录", description = "司机端注销当前访问令牌")
    @ApiResponse(responseCode = "200", description = "退出请求处理完成")
    @PostMapping("driver-logout")
    JsonVO<String> driverLogout();
}
