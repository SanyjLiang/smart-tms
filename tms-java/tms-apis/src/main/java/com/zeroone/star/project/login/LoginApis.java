package com.zeroone.star.project.login;

import com.zeroone.star.project.dto.login.LoginDTO;
import com.zeroone.star.project.dto.login.Oauth2TokenDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.LoginEnterpriseVO;
import com.zeroone.star.project.vo.login.LoginVO;
import com.zeroone.star.project.vo.login.MenuTreeVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestParam;

import java.util.List;

/**
 * 管理端登录接口。
 */
@Tag(name = "登录-管理端", description = "管理端企业信息、账号登录、当前用户、菜单和退出接口")
public interface LoginApis {

    /**
     * 根据企业名称获取登录页企业信息。
     *
     * @param enterpriseName 企业名称
     * @return 企业公开展示信息
     */
    @Operation(summary = "获取企业信息", description = "根据企业名称查询企业ID及登录页展示信息")
    @ApiResponse(responseCode = "200", description = "企业信息查询完成")
    @GetMapping("enterprise")
    JsonVO<LoginEnterpriseVO> getLoginEnterprise(
            @Parameter(description = "企业名称", required = true, example = "零壹物流")
            @RequestParam("enterpriseName") String enterpriseName);

    /**
     * 管理端账号登录。
     *
     * @param dto 账号登录请求
     * @return OAuth2访问令牌
     */
    @Operation(summary = "账号登录", description = "使用企业ID、登录账号、密码和图形验证码完成员工身份认证并返回访问令牌")
    @ApiResponses({
            @ApiResponse(responseCode = "200", description = "登录请求处理完成"),
            @ApiResponse(responseCode = "401", description = "账号、密码或验证码错误")
    })
    @PostMapping("auth-login")
    JsonVO<Oauth2TokenDTO> authLogin(
            @Parameter(description = "账号登录请求", required = true)
            @Valid @RequestBody LoginDTO dto);

    /**
     * 获取当前用户信息。
     *
     * @return 当前员工信息、角色和权限
     */
    @Operation(summary = "获取当前用户信息", description = "根据访问令牌返回当前登录员工的基础信息、角色和权限")
    @ApiResponses({
            @ApiResponse(responseCode = "200", description = "当前用户信息查询完成"),
            @ApiResponse(responseCode = "401", description = "未登录或访问令牌已过期")
    })
    @GetMapping("current-user")
    JsonVO<LoginVO> getCurrUser();

    /**
     * 获取当前用户菜单。
     *
     * @return 菜单树
     */
    @Operation(summary = "获取当前用户菜单", description = "根据当前员工角色和菜单授权返回前端导航菜单树")
    @ApiResponses({
            @ApiResponse(responseCode = "200", description = "菜单查询完成"),
            @ApiResponse(responseCode = "401", description = "未登录或访问令牌已过期")
    })
    @GetMapping("get-menus")
    JsonVO<List<MenuTreeVO>> getMenus();

    /**
     * 管理端退出登录。
     *
     * @return 退出结果
     */
    @Operation(summary = "退出登录", description = "管理端注销当前访问令牌")
    @ApiResponse(responseCode = "200", description = "退出请求处理完成")
    @PostMapping("logout")
    JsonVO<String> logout();
}
