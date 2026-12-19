package com.zeroone.star.login.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.zeroone.star.login.entity.driver.Driver;
import com.zeroone.star.login.entity.enterprise.Enterprise;
import com.zeroone.star.login.mapper.DriverMapper;
import com.zeroone.star.login.mapper.EnterpriseMapper;
import com.zeroone.star.login.service.IDriverLoginService;
import com.zeroone.star.login.service.OauthService;
import com.zeroone.star.project.components.cache.UserInfoCache;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.components.sms.aliyun.PnsComponent;
import com.zeroone.star.project.components.sms.aliyun.PnsResult;
import com.zeroone.star.project.constant.RedisConstant;
import com.zeroone.star.project.dto.login.DriverLoginCodeDTO;
import com.zeroone.star.project.dto.login.DriverLoginDTO;
import com.zeroone.star.project.dto.login.Oauth2TokenDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.SmsCodeVO;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.data.redis.core.StringRedisTemplate;
import org.springframework.stereotype.Service;
import org.springframework.util.LinkedMultiValueMap;
import org.springframework.util.MultiValueMap;
import org.springframework.util.StringUtils;

import java.time.Duration;
import java.util.Map;

/**
 * 司机端登录业务服务实现。
 */
@Service
@Slf4j
public class DriverLoginServiceImpl implements IDriverLoginService {

    /**
     * 号码认证服务平台默认签名
     */
    @Value("${aliyun.pns.sign-name:速通互联验证码}")
    private String pnsSignName;

    /**
     * 号码认证服务平台默认模板 Code
     */
    @Value("${aliyun.pns.template-code:100001}")
    private String pnsTemplateCode;
    private static final String BEARER_PREFIX = "Bearer ";

    @Resource
    private DriverMapper driverMapper;

    @Resource
    private PnsComponent pnsComponent;

    @Resource
    private EnterpriseMapper enterpriseMapper;

    @Resource
    private StringRedisTemplate redis;

    @Resource
    private OauthService oauthService;

    @Resource
    private UserHolder userHolder;

    @Resource
    private UserInfoCache userInfoCache;

    @Value("${zo.oauth2.pc-id:tms-pc}")
    private String pcClientId;

    @Value("${zo.oauth2.pc-secret:tms-pc-local-secret}")
    private String pcClientSecret;

    @Value("${login.captcha.sms-verify-enabled:true}")
    private boolean smsVerifyEnabled;

    @Override
    public JsonVO<SmsCodeVO> sendLoginCode(DriverLoginCodeDTO dto) {
        if (dto == null) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "登录信息不能为空");
        }
        Enterprise enterprise = enterpriseMapper.selectById(dto.getEnterpriseId());
        if (enterprise == null
                || Integer.valueOf(1).equals(enterprise.getDisabledFlag())
                || Integer.valueOf(1).equals(enterprise.getDeletedFlag())) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "企业不存在或不可用");
        }
        Driver driver = findValidDriver(dto.getEnterpriseId(), dto.getTelephone());
        if (driver == null) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "该企业下不存在已启用且审核通过的司机");
        }

        String cooldownKey = smsStateKey(RedisConstant.DRIVER_SMS_COOLDOWN_PREFIX,
                driver.getEnterpriseId(), driver.getTelephone());
        String issuedKey = smsStateKey(RedisConstant.DRIVER_SMS_ISSUED_PREFIX,
                driver.getEnterpriseId(), driver.getTelephone());
        try {
            Boolean acquired = redis.opsForValue().setIfAbsent(cooldownKey, "1",
                    Duration.ofSeconds(RedisConstant.DRIVER_SMS_RESEND_INTERVAL_SECONDS));
            if (!Boolean.TRUE.equals(acquired)) {
                return JsonVO.create(null, ResultStatus.FAIL.getCode(), "验证码发送过于频繁，请稍后重试");
            }
            redis.opsForValue().set(issuedKey, "1",
                    Duration.ofSeconds(RedisConstant.DRIVER_SMS_CODE_TTL_SECONDS));
        } catch (Exception exception) {
            log.warn("记录司机短信验证码状态失败: {}", safeMessage(exception));
            redis.delete(cooldownKey);
            return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "验证码服务暂不可用");
        }

        SmsCodeVO vo = buildSmsCodeVO();
        if (!smsVerifyEnabled) {
            log.info("短信验证码已通过启动配置关闭，跳过真实短信发送，phone={}", driver.getTelephone());
            return JsonVO.success(vo);
        }

        Map<String, String> templateParams = Map.of("code", "##code##", "min", "5");
        PnsResult result = pnsComponent.sendVerifyCode(driver.getTelephone(), pnsSignName,
                pnsTemplateCode, templateParams);
        if (result == null || !PnsResult.OK_CODE.equals(result.getCode())) {
            log.warn("司机登录验证码发送失败: {}", result.getMessage());
            redis.delete(issuedKey);
            redis.delete(cooldownKey);
            return JsonVO.fail("验证码发送失败，请稍后重试");
        }
        return JsonVO.success(vo);
    }

    @Override
    public JsonVO<Oauth2TokenDTO> driverLogin(DriverLoginDTO dto) {
        if (dto == null) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "登录信息不能为空");
        }
        MultiValueMap<String, String> parameters = new LinkedMultiValueMap<>();
        parameters.add("grant_type", "sms_code");
        parameters.add("client_id", pcClientId);
        parameters.add("client_secret", pcClientSecret);
        parameters.add("username", dto.getTelephone());
        parameters.add("enterprise_id", String.valueOf(dto.getEnterpriseId()));
        parameters.add("sms_code", dto.getSmsCode());

        Map<String, Object> response;
        try {
            response = oauthService.postAccessToken(parameters);
        } catch (Exception exception) {
            log.warn("调用 OAuth2 司机登录接口失败: {}", safeMessage(exception));
            return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "认证服务暂不可用");
        }

        if (response == null) {
            return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "认证服务未返回结果");
        }
        if (response.containsKey(OauthService.ERROR_KEY)) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED.getCode(), "手机号或短信验证码错误");
        }

        Oauth2TokenDTO token = toTokenDTO(response);
        if (!StringUtils.hasText(token.getToken())) {
            return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "认证服务未返回访问令牌");
        }
        return JsonVO.success(token);
    }

    @Override
    public JsonVO<String> driverLogout() {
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
                log.warn("OAuth2 撤销司机令牌失败: {}", result);
                return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "退出失败，请稍后重试");
            }
        } catch (Exception exception) {
            log.warn("调用 OAuth2 撤销司机令牌失败: {}", safeMessage(exception));
            return JsonVO.create(null, ResultStatus.SERVER_BUSY.getCode(), "退出失败，请稍后重试");
        }

        try {
            userInfoCache.remCurrentUserInfoCache();
        } catch (Exception exception) {
            log.warn("清理司机用户缓存失败: {}", safeMessage(exception));
        }
        return JsonVO.success("退出成功");
    }

    /**
     * 查询企业下已激活且审核通过、未删除的司机。
     */
    private Driver findValidDriver(Long enterpriseId, String telephone) {
        if (enterpriseId == null || !StringUtils.hasText(telephone)) {
            return null;
        }
        return driverMapper.selectOne(new LambdaQueryWrapper<Driver>()
                .eq(Driver::getEnterpriseId, enterpriseId)
                .eq(Driver::getTelephone, telephone.trim())
                .eq(Driver::getStatus, 1)
                .eq(Driver::getAuditStatus, 2)
                .eq(Driver::getDeletedFlag, 0)
                .last("LIMIT 1"));
    }

    private SmsCodeVO buildSmsCodeVO() {
        SmsCodeVO vo = new SmsCodeVO();
        vo.setExpireSeconds((int) RedisConstant.DRIVER_SMS_CODE_TTL_SECONDS);
        vo.setResendIntervalSeconds((int) RedisConstant.DRIVER_SMS_RESEND_INTERVAL_SECONDS);
        return vo;
    }

    private String smsStateKey(String prefix, Long enterpriseId, String telephone) {
        return prefix + enterpriseId + ":" + telephone.trim();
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
}
