package com.zeroone.star.login.service.impl;

import cn.hutool.core.bean.BeanUtil;
import cn.hutool.json.JSONUtil;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.zeroone.star.login.entity.enterprise.Enterprise;
import com.zeroone.star.login.mapper.EnterpriseMapper;
import com.zeroone.star.login.service.ICaptchaService;
import com.zeroone.star.login.service.ILoginService;
import com.zeroone.star.login.service.IMenuService;
import com.zeroone.star.login.service.OauthService;
import com.zeroone.star.project.components.cache.UserInfoCache;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.constant.RedisConstant;
import com.zeroone.star.project.dto.login.LoginDTO;
import com.zeroone.star.project.dto.login.Oauth2TokenDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.enums.login.LoginUserType;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.LoginEnterpriseVO;
import com.zeroone.star.project.vo.login.LoginVO;
import com.zeroone.star.project.vo.login.MenuTreeVO;
import com.zeroone.star.project.vo.login.PermissionVO;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.stereotype.Service;
import org.springframework.util.LinkedMultiValueMap;
import org.springframework.util.MultiValueMap;
import org.springframework.util.StringUtils;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;

/**
 * 管理端登录业务服务实现。
 *
 * <p>负责登录页企业信息、PC 账号认证、当前用户、菜单和退出登录。</p>
 */
@Service
@Slf4j
public class LoginServiceImpl implements ILoginService {

    private static final String BEARER_PREFIX = "Bearer ";

    @Resource
    private UserHolder userHolder;

    @Resource
    private IMenuService menuService;

    @Resource
    private UserInfoCache userInfoCache;

    @Resource
    private OauthService oauthService;

    @Resource
    private ICaptchaService captchaService;

    @Resource
    private EnterpriseMapper enterpriseMapper;

    @Value("${zo.oauth2.pc-id:tms-pc}")
    private String pcClientId;

    @Value("${zo.oauth2.pc-secret:tms-pc-local-secret}")
    private String pcClientSecret;

    @Value("${login.captcha.verify-enabled:true}")
    private boolean captchaVerifyEnabled;

    @Override
    public JsonVO<LoginEnterpriseVO> getLoginEnterprise(String enterpriseName) {
        if (!StringUtils.hasText(enterpriseName)) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "企业名称不能为空");
        }

        List<Enterprise> enterprises = enterpriseMapper.selectList(new LambdaQueryWrapper<Enterprise>()
                .eq(Enterprise::getEnterpriseName, enterpriseName.trim())
                .eq(Enterprise::getDisabledFlag, 0)
                .eq(Enterprise::getDeletedFlag, 0)
                .orderByAsc(Enterprise::getEnterpriseId));
        if (enterprises.isEmpty()) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "未找到对应的企业信息");
        }
        if (enterprises.size() > 1) {
            log.warn("企业名称存在重复记录，enterpriseName={}, count={}", enterpriseName, enterprises.size());
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "企业名称存在重复，请联系管理员");
        }

        LoginEnterpriseVO vo = new LoginEnterpriseVO();
        BeanUtil.copyProperties(enterprises.get(0), vo);
        return JsonVO.success(vo);
    }

    @Override
    public JsonVO<Oauth2TokenDTO> authLogin(LoginDTO dto) {
        if (dto == null) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "登录信息不能为空");
        }
        if (captchaVerifyEnabled) {
            JsonVO<Boolean> captchaResult = verifyCaptcha(dto);
            if (captchaResult != null && captchaResult.getCode() != ResultStatus.SUCCESS.getCode()) {
                return JsonVO.create(null, captchaResult.getCode(), captchaResult.getMessage());
            }
        }

        MultiValueMap<String, String> parameters = new LinkedMultiValueMap<>();
        parameters.add("grant_type", "password");
        parameters.add("client_id", pcClientId);
        parameters.add("client_secret", pcClientSecret);
        parameters.add("username", dto.getUsername());
        parameters.add("password", dto.getPassword());
        parameters.add("enterprise_id", String.valueOf(dto.getEnterpriseId()));

        Map<String, Object> response;
        try {
            response = oauthService.postAccessToken(parameters);
        } catch (Exception exception) {
            log.warn("调用 OAuth2 登录接口失败: {}", safeMessage(exception));
            return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "认证服务暂不可用");
        }

        if (response == null) {
            return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "认证服务未返回结果");
        }
        if (response.containsKey(OauthService.ERROR_KEY)) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED.getCode(), "登录失败，请检查企业、账号和密码");
        }

        Oauth2TokenDTO token = toTokenDTO(response);
        if (!StringUtils.hasText(token.getToken())) {
            return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "认证服务未返回访问令牌");
        }
        return JsonVO.success(token);
    }

    @Override
    public JsonVO<LoginVO> getCurrUser() {
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser == null || !StringUtils.hasText(currentUser.getId())) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        LoginVO vo = new LoginVO();
        BeanUtil.copyProperties(currentUser, vo, "userType");
        LoginUserType userType = Integer.valueOf(2).equals(currentUser.getUserType())
                ? LoginUserType.DRIVER
                : LoginUserType.EMPLOYEE;
        vo.setUserType(userType);
        vo.setPerms(userType == LoginUserType.EMPLOYEE
                ? listCachePerms(currentUser.getId())
                : new ArrayList<>());
        return JsonVO.success(vo);
    }

    @Override
    public JsonVO<List<MenuTreeVO>> getMenus() {
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser == null || !StringUtils.hasText(currentUser.getId())) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        if (currentUser.getEnterpriseId() == null) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED.getCode(), "当前凭证缺少企业信息");
        }
        List<MenuTreeVO> menus = menuService.listMenuByRoleCodes(
                currentUser.getRoles(), currentUser.getEnterpriseId());
        return JsonVO.success(menus);
    }

    @Override
    public JsonVO<String> logout() {
        String token = userHolder.getCurrentToken();
        if (!StringUtils.hasText(token)) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }

        try {
            MultiValueMap<String, String> parameters = new LinkedMultiValueMap<>();
            parameters.add("token", token);
            parameters.add("client_id", pcClientId);
            parameters.add("client_secret", pcClientSecret);
            Map<String, Object> result = oauthService.revokeToken(parameters);
            if (result != null && result.containsKey(OauthService.ERROR_KEY)) {
                log.warn("OAuth2 撤销令牌失败: {}", result);
                return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "退出失败，请稍后重试");
            }
        } catch (Exception exception) {
            log.warn("调用 OAuth2 撤销接口失败: {}", safeMessage(exception));
            return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "退出失败，请稍后重试");
        }

        try {
            userInfoCache.remCurrentUserInfoCache();
        } catch (Exception exception) {
            log.warn("清理用户权限缓存失败: {}", safeMessage(exception));
        }
        return JsonVO.success("退出成功");
    }

    private JsonVO<Boolean> verifyCaptcha(LoginDTO dto) {
        if (!StringUtils.hasText(dto.getCaptchaUuid()) || !StringUtils.hasText(dto.getCaptchaCode())) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED.getCode(), "请输入图形验证码");
        }
        try {
            boolean valid = captchaService.verifyAndConsume(dto.getCaptchaUuid(), dto.getCaptchaCode());
            if (!valid) {
                return JsonVO.create(null, ResultStatus.UNAUTHORIZED.getCode(), "图形验证码错误或已过期");
            }
        } catch (Exception exception) {
            log.warn("校验图形验证码失败: {}", safeMessage(exception));
            return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "验证码服务暂不可用");
        }
        return JsonVO.success(true);
    }

    private Oauth2TokenDTO toTokenDTO(Map<String, Object> response) {
        Oauth2TokenDTO token = new Oauth2TokenDTO();
        token.setToken(stringValue(response, "access_token"));
        token.setRefreshToken(stringValue(response, "refresh_token"));
        token.setTokenHead(BEARER_PREFIX);
        Object expiresIn = response.get("expires_in");
        if (expiresIn instanceof Number number) {
            token.setExpiresIn(number.intValue());
        } else if (expiresIn != null) {
            try {
                token.setExpiresIn(Integer.valueOf(expiresIn.toString()));
            } catch (NumberFormatException ignored) {
                // 非数字有效期的兼容处理：令牌本身仍可返回，不因展示字段缺失阻断登录
            }
        }
        return token;
    }

    private String stringValue(Map<String, Object> response, String key) {
        Object value = response.get(key);
        return value == null ? null : value.toString();
    }

    private String safeMessage(Exception exception) {
        return StringUtils.hasText(exception.getMessage()) ? exception.getMessage() : exception.getClass().getSimpleName();
    }

    /**
     * 从用户信息缓存中读取指定用户的权限列表。
     *
     * @param userId 用户编号
     * @return 权限列表
     */
    private List<PermissionVO> listCachePerms(String userId) {
        String permsJson = userInfoCache.getCurrentUserInfoFromCache(RedisConstant.USER_INFO_PERMS_FIELD);
        if (!StringUtils.hasText(permsJson)) {
            try {
                permsJson = oauthService.reloadUserPermsCache(Long.valueOf(userId));
            } catch (NumberFormatException e) {
                // 当前用户标识必须符合数据库 bigint 主键格式，否则直接按无权限处理
                return new ArrayList<>();
            }
        }
        if (!StringUtils.hasText(permsJson)) {
            return new ArrayList<>();
        }
        return JSONUtil.toList(permsJson, PermissionVO.class);
    }
}
