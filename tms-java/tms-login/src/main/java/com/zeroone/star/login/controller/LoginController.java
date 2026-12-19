package com.zeroone.star.login.controller;

import com.zeroone.star.login.service.ILoginService;
import com.zeroone.star.project.dto.login.LoginDTO;
import com.zeroone.star.project.dto.login.Oauth2TokenDTO;
import com.zeroone.star.project.login.LoginApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.LoginEnterpriseVO;
import com.zeroone.star.project.vo.login.LoginVO;
import com.zeroone.star.project.vo.login.MenuTreeVO;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * 管理端登录接口实现。
 *
 * <p>当前阶段只完成接口契约，未进入业务开发的方法统一返回“功能尚未实现”。</p>
 */
@RestController
public class LoginController implements LoginApis {

    @Resource
    private ILoginService loginService;

    @Override
    public JsonVO<LoginEnterpriseVO> getLoginEnterprise(@RequestParam("enterpriseName") String enterpriseName) {
        return loginService.getLoginEnterprise(enterpriseName);
    }

    @Override
    public JsonVO<Oauth2TokenDTO> authLogin(@Valid @RequestBody LoginDTO dto) {
        return loginService.authLogin(dto);
    }

    @Override
    public JsonVO<LoginVO> getCurrUser() {
        return loginService.getCurrUser();
    }

    @Override
    public JsonVO<List<MenuTreeVO>> getMenus() {
        return loginService.getMenus();
    }

    @Override
    public JsonVO<String> logout() {
        return loginService.logout();
    }
}
