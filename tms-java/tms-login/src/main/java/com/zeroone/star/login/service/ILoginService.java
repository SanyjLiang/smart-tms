package com.zeroone.star.login.service;

import com.zeroone.star.project.dto.login.LoginDTO;
import com.zeroone.star.project.dto.login.Oauth2TokenDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.LoginEnterpriseVO;
import com.zeroone.star.project.vo.login.LoginVO;
import com.zeroone.star.project.vo.login.MenuTreeVO;

import java.util.List;

/**
 * 管理端登录业务服务。
 */
public interface ILoginService {

    /**
     * 根据企业名称获取登录页企业信息。
     *
     * @param enterpriseName 企业名称
     * @return 企业公开展示信息
     */
    JsonVO<LoginEnterpriseVO> getLoginEnterprise(String enterpriseName);

    /**
     * 管理端账号登录。
     *
     * @param dto 账号登录请求
     * @return OAuth2 访问令牌
     */
    JsonVO<Oauth2TokenDTO> authLogin(LoginDTO dto);

    /**
     * 获取当前登录用户信息。
     *
     * @return 当前用户信息
     */
    JsonVO<LoginVO> getCurrUser();

    /**
     * 获取当前登录用户的菜单树。
     *
     * @return 菜单树
     */
    JsonVO<List<MenuTreeVO>> getMenus();

    /**
     * 管理端退出登录。
     *
     * @return 退出结果
     */
    JsonVO<String> logout();
}
