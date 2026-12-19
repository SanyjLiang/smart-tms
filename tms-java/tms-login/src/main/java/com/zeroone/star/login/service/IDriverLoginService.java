package com.zeroone.star.login.service;

import com.zeroone.star.project.dto.login.DriverLoginCodeDTO;
import com.zeroone.star.project.dto.login.DriverLoginDTO;
import com.zeroone.star.project.dto.login.Oauth2TokenDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.SmsCodeVO;

/**
 * 司机端登录业务服务。
 */
public interface IDriverLoginService {

    /**
     * 获取司机登录短信验证码。
     *
     * @param dto 手机号和企业信息
     * @return 验证码发送结果
     */
    JsonVO<SmsCodeVO> sendLoginCode(DriverLoginCodeDTO dto);

    /**
     * 司机端验证码登录。
     *
     * @param dto 司机登录请求
     * @return OAuth2 访问令牌
     */
    JsonVO<Oauth2TokenDTO> driverLogin(DriverLoginDTO dto);

    /**
     * 司机端退出登录。
     *
     * @return 退出结果
     */
    JsonVO<String> driverLogout();
}
