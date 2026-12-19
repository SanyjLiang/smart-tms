package com.zeroone.star.login.controller;

import com.zeroone.star.login.service.IDriverLoginService;
import com.zeroone.star.project.dto.login.DriverLoginCodeDTO;
import com.zeroone.star.project.dto.login.DriverLoginDTO;
import com.zeroone.star.project.dto.login.Oauth2TokenDTO;
import com.zeroone.star.project.login.DriverLoginApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.SmsCodeVO;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

/**
 * 司机端登录接口实现。
 */
@RestController
public class DriverLoginController implements DriverLoginApis {

    @Resource
    private IDriverLoginService driverLoginService;

    @Override
    public JsonVO<SmsCodeVO> sendLoginCode(@Valid @RequestBody DriverLoginCodeDTO dto) {
        return driverLoginService.sendLoginCode(dto);
    }

    @Override
    public JsonVO<Oauth2TokenDTO> driverLogin(@Valid @RequestBody DriverLoginDTO dto) {
        return driverLoginService.driverLogin(dto);
    }

    @Override
    public JsonVO<String> driverLogout() {
        return driverLoginService.driverLogout();
    }
}
