package com.zeroone.star.j1.profile.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.zeroone.star.j1.profile.components.SmsCodeCache;
import com.zeroone.star.j1.profile.entity.Employee;
import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.j1.profile.mapper.EmployeeMapper;
import com.zeroone.star.j1.profile.service.IEmployeeService;
import com.zeroone.star.j1.profile.service.IProfileService;
import com.zeroone.star.project.components.jwt.JwtComponent;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.components.sms.aliyun.KeyConfig;
import com.zeroone.star.project.components.sms.aliyun.SmsComponent;
import com.zeroone.star.project.components.sms.aliyun.SmsResult;
import com.zeroone.star.project.constant.RedisConstant;
import com.zeroone.star.project.dto.j1.profile.PasswordUpdateDTO;
import com.zeroone.star.project.dto.j1.profile.ProfileUpdateDTO;
import com.zeroone.star.project.vo.j1.profile.ProfileVO;
import com.zeroone.star.project.vo.login.PermissionVO;
import cn.hutool.json.JSONObject;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.data.redis.core.StringRedisTemplate;
import org.springframework.security.crypto.bcrypt.BCryptPasswordEncoder;
import org.springframework.security.crypto.password.PasswordEncoder;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.time.Duration;
import java.time.Instant;
import java.time.LocalDateTime;
import java.time.ZoneId;
import java.util.List;
import java.util.Map;
import java.util.regex.Pattern;

/**
 * <p>
 * 描述：个人中心业务实现
 * <p>
 * 覆盖「刷新权限 / 查资料 / 改资料 / 换绑手机号 / 改密码」五条链路。
 * 所有入口都以登录态解析出的 employeeId 为唯一操作对象，
 * 不接受前端传入的员工编号，避免越权改他人资料。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j1-MYFeng66
 * @version 1.0.0
 */
@Slf4j
@Service
public class ProfileServiceImpl implements IProfileService {

    /**
     * 换绑手机号场景标识，用于隔离不同业务的验证码
     */
    private static final String SCENE_CHANGE_PHONE = "change-phone";

    /**
     * 短信模板中验证码的占位符名称
     */
    private static final String TEMPLATE_PARAM_CODE = "code";

    /**
     * 性别取值上限（0 男 / 1 女 / 2 其他）
     */
    private static final byte GENDER_MAX = 2;

    /**
     * 验证码允许的最大错误次数，超过即作废，防止 6 位码被穷举
     */
    private static final int MAX_CODE_ATTEMPTS = 5;

    /**
     * 大陆手机号格式：1 开头，第二位 3-9，共 11 位
     */
    private static final Pattern PHONE_PATTERN = Pattern.compile("^1[3-9]\\d{9}$");

    @Resource
    private IEmployeeService employeeService;

    @Resource
    private EmployeeMapper employeeMapper;

    @Resource
    private SmsCodeCache smsCodeCache;

    @Resource
    private SmsComponent smsComponent;

    @Resource
    private KeyConfig smsKeyConfig;

    @Resource
    private JwtComponent jwtComponent;

    @Resource
    private UserHolder userHolder;

    @Resource
    private StringRedisTemplate stringRedisTemplate;

    /**
     * 短信签名，来自 Nacos 的 key-config.yaml
     */
    @Value("${aliyun.sms.sign-name:}")
    private String smsSignName;

    /**
     * 换绑手机号短信模板编号
     */
    @Value("${aliyun.sms.template-code:}")
    private String smsTemplateCode;

    /**
     * 与登录模块保持一致：t_employee.login_pwd 存 $2a$ 开头的 BCrypt 哈希
     */
    private final PasswordEncoder passwordEncoder = new BCryptPasswordEncoder();

    @Override
    public List<PermissionVO> refreshPermissions(Long employeeId) {
        Employee employee = requireEmployee(employeeId);
        // 超管在 t_role_employee 中没有绑定记录，按角色查会得到空权限，需要单独走全量
        if (isSuperAdmin(employee)) {
            return employeeMapper.selectAllPermissions();
        }
        return employeeMapper.selectPermissionsByEmployeeId(employeeId);
    }

    @Override
    public ProfileVO getProfile(Long employeeId) {
        return toProfileVO(requireEmployee(employeeId));
    }

    @Override
    public void updateProfile(Long employeeId, ProfileUpdateDTO dto) {
        if (dto == null) {
            throw new BusinessException("个人资料不能为空");
        }
        Employee employee = requireEmployee(employeeId);
        validateGender(dto.getGender());

        String newPhone = dto.getPhone() == null ? null : dto.getPhone().trim();
        boolean phoneChanged = StringUtils.hasText(newPhone) && !newPhone.equals(employee.getPhone());
        if (phoneChanged) {
            verifySmsCode(employeeId, newPhone, dto.getSmsCode());
        }

        Employee update = new Employee();
        update.setActualName(dto.getActualName().trim());
        update.setGender(dto.getGender());
        if (phoneChanged) {
            update.setPhone(newPhone);
        }
        if (dto.getRemark() != null) {
            update.setRemark(dto.getRemark());
        }

        // 单表更新，字段为 null 时 MyBatis-Plus 自动忽略，无需事务
        // 前端若回传了 updateTime，则把它作为乐观锁条件：两个窗口先后提交时，
        // 后提交的一方更新不到任何行，得到「已被他人修改」而不是静默覆盖
        LambdaUpdateWrapper<Employee> wrapper = new LambdaUpdateWrapper<Employee>()
                .eq(Employee::getEmployeeId, employeeId);
        boolean withVersion = dto.getUpdateTime() != null;
        if (withVersion) {
            wrapper.eq(Employee::getUpdateTime, dto.getUpdateTime());
        }
        if (!employeeService.update(update, wrapper)) {
            if (withVersion) {
                throw new BusinessException("资料已被其他人修改，请刷新后重试");
            }
            throw new BusinessException("个人信息修改失败，请稍后重试");
        }
        log.info("员工 {} 修改个人信息，手机号是否变更：{}", employeeId, phoneChanged);
    }

    @Override
    public void sendPhoneChangeCode(Long employeeId, String phone) {
        Employee employee = requireEmployee(employeeId);
        phone = phone == null ? null : phone.trim();
        if (!PHONE_PATTERN.matcher(phone == null ? "" : phone).matches()) {
            throw new BusinessException("手机号格式不正确");
        }
        if (phone.equals(employee.getPhone())) {
            throw new BusinessException("新手机号与当前手机号相同，无需更换");
        }
        if (isPhoneOccupied(phone, employeeId)) {
            throw new BusinessException("该手机号已被其他员工使用");
        }
        long remain = smsCodeCache.getResendRemainSeconds(SCENE_CHANGE_PHONE, phone);
        if (remain > 0) {
            throw new BusinessException("发送过于频繁，请 " + remain + " 秒后再试");
        }

        String code = smsCodeCache.generateCode();
        smsCodeCache.saveCode(SCENE_CHANGE_PHONE, phone, code);
        try {
            sendSms(phone, code);
        } catch (RuntimeException e) {
            // 发送失败必须把验证码清掉，否则 60 秒内用户既收不到码也重发不了
            smsCodeCache.removeCode(SCENE_CHANGE_PHONE, phone);
            throw e;
        }
    }

    @Override
    public void updatePassword(Long employeeId, PasswordUpdateDTO dto) {
        if (dto == null) {
            throw new BusinessException("密码信息不能为空");
        }
        Employee employee = requireEmployee(employeeId);
        if (!dto.getNewPassword().equals(dto.getConfirmNewPassword())) {
            throw new BusinessException("两次输入的新密码不一致");
        }
        if (dto.getNewPassword().equals(dto.getOldPassword())) {
            throw new BusinessException("新密码不能与原密码相同");
        }
        if (!matchesPassword(dto.getOldPassword(), employee.getLoginPwd())) {
            throw new BusinessException("原密码错误");
        }

        Employee update = new Employee();
        update.setEmployeeId(employeeId);
        update.setLoginPwd(passwordEncoder.encode(dto.getNewPassword()));
        update.setLastEditPwdDate(LocalDateTime.now());
        if (!employeeService.updateById(update)) {
            throw new BusinessException("密码修改失败，请稍后重试");
        }
        // 网关只校验 JWT 与 Redis 注销状态，因此需要写入改密时间，拒绝此前签发的旧访问令牌。
        // 加 1 秒缓冲避免同一秒内旧令牌绕过比较；有效期覆盖刷新令牌周期。
        long invalidBeforeEpochSecond = Instant.now().plusSeconds(1).getEpochSecond();
        try {
            stringRedisTemplate.opsForValue().set(
                    RedisConstant.PASSWORD_CHANGED_AT_PREFIX + "1:" + employeeId,
                    String.valueOf(invalidBeforeEpochSecond),
                    Duration.ofHours(25));
        } catch (RuntimeException e) {
            log.error("记录员工 {} 改密时间失败，网关旧令牌失效校验可能暂不生效", employeeId, e);
        }
        log.info("员工 {} 修改登录密码，需使用新密码重新登录", employeeId);
    }

    /**
     * 校验换绑手机号的验证码
     *
     * @param employeeId 员工编号
     * @param phone      新手机号
     * @param smsCode    用户提交的验证码
     */
    private void verifySmsCode(Long employeeId, String phone, String smsCode) {
        if (!StringUtils.hasText(smsCode)) {
            throw new BusinessException("更换手机号需填写短信验证码");
        }
        if (isPhoneOccupied(phone, employeeId)) {
            throw new BusinessException("该手机号已被其他员工使用");
        }
        String cached = smsCodeCache.getCode(SCENE_CHANGE_PHONE, phone);
        if (cached == null) {
            throw new BusinessException("验证码已失效，请重新获取");
        }
        if (!cached.equals(smsCode)) {
            int fails = smsCodeCache.recordFailure(SCENE_CHANGE_PHONE, phone);
            if (fails >= MAX_CODE_ATTEMPTS) {
                // 次数用尽直接作废，用户必须重新获取，避免 6 位码在 5 分钟内被穷举
                smsCodeCache.removeCode(SCENE_CHANGE_PHONE, phone);
                smsCodeCache.clearFailures(SCENE_CHANGE_PHONE, phone);
                log.warn("员工 {} 换号验证码连续错误 {} 次，已作废", employeeId, fails);
                throw new BusinessException("验证码错误次数过多，请重新获取");
            }
            throw new BusinessException("验证码不正确，还可尝试 " + (MAX_CODE_ATTEMPTS - fails) + " 次");
        }
        // 验证码一次性使用，校验通过立即删除，并清空失败计数
        smsCodeCache.removeCode(SCENE_CHANGE_PHONE, phone);
        smsCodeCache.clearFailures(SCENE_CHANGE_PHONE, phone);
    }

    /**
     * 调用阿里云短信发送验证码
     * <p>
     * 未配置 AK/SK 或模板时进入开发模式：验证码只写日志不真实下发，
     * 便于本地无短信通道时跑通全流程，日志中会带有验证码。
     * </p>
     *
     * @param phone 手机号
     * @param code  验证码
     */
    private void sendSms(String phone, String code) {
        boolean configMissing = !StringUtils.hasText(smsKeyConfig.getAk())
                || !StringUtils.hasText(smsKeyConfig.getSk())
                || !StringUtils.hasText(smsSignName)
                || !StringUtils.hasText(smsTemplateCode);
        if (configMissing) {
            log.warn("[开发模式] 短信配置缺失，验证码未真实下发。phone={}, code={}", phone, code);
            return;
        }

        SmsResult result = smsComponent.sendSms(phone, smsSignName, smsTemplateCode,
                Map.of(TEMPLATE_PARAM_CODE, code));
        if (!"OK".equalsIgnoreCase(result.getCode())) {
            log.warn("验证码发送失败，phone={}, code={}, message={}", phone, result.getCode(), result.getMessage());
            throw new BusinessException("验证码发送失败，请稍后重试");
        }
    }

    /**
     * 比对密码
     * <p>
     * 历史数据可能存在非 BCrypt 的密码（如 32 位 MD5），
     * 此时 BCrypt 比对会抛异常，这里转为可读的业务提示，避免暴露堆栈。
     * </p>
     */
    private boolean matchesPassword(String rawPassword, String encodedPassword) {
        try {
            return passwordEncoder.matches(rawPassword, encodedPassword);
        } catch (IllegalArgumentException e) {
            log.warn("密码存储格式不是 BCrypt，无法校验：{}", e.getMessage());
            throw new BusinessException("账号密码格式异常，请联系管理员重置密码");
        }
    }

    /**
     * 手机号是否已被其他员工占用（已删除的账号不参与判断）
     */
    private boolean isPhoneOccupied(String phone, Long employeeId) {
        Long count = employeeService.count(new LambdaQueryWrapper<Employee>()
                .eq(Employee::getPhone, phone)
                .ne(Employee::getEmployeeId, employeeId)
                .eq(Employee::getDeletedFlag, 0));
        return count != null && count > 0;
    }

    /**
     * 读取员工并做有效性校验
     */
    private Employee requireEmployee(Long employeeId) {
        if (employeeId == null) {
            throw new BusinessException("未获取到登录用户信息，请重新登录");
        }
        Employee employee = employeeService.getById(employeeId);
        if (employee == null || isFlagOn(employee.getDeletedFlag())) {
            throw new BusinessException("员工不存在或已被删除");
        }
        if (isFlagOn(employee.getLeaveFlag())) {
            throw new BusinessException("账号已离职，无法操作");
        }
        // 被管理员停用的账号即使持有效令牌也不能继续改资料
        if (isFlagOn(employee.getDisabledFlag())) {
            throw new BusinessException("账号已被停用，请联系管理员");
        }
        // 改密之前签发的令牌一律拒绝，等价于「改密后强制重新登录」
        assertTokenNotIssuedBeforePasswordChange(employee);
        return employee;
    }

    /**
     * 校验当前令牌是否早于最近一次改密
     * <p>
     * 令牌由 OAuth2 授权服务签发，本模块没有主动吊销的能力，但可以拒绝旧令牌：
     * 取 JWT 的 iat（签发时间）与 t_employee.last_edit_pwd_date 比较，
     * 早于改密时间即视为已失效。走网关时原始 token 不会透传到业务服务（只带 user 头），
     * 此时该方法自然跳过，吊销由网关侧负责。
     * </p>
     */
    private void assertTokenNotIssuedBeforePasswordChange(Employee employee) {
        LocalDateTime pwdChangedAt = employee.getLastEditPwdDate();
        if (pwdChangedAt == null) {
            return;
        }
        Long issuedAt = readTokenIssuedAtMillis();
        if (issuedAt == null) {
            return;
        }
        long pwdChangedAtMillis = pwdChangedAt.atZone(ZoneId.systemDefault()).toInstant().toEpochMilli();
        if (issuedAt < pwdChangedAtMillis) {
            throw new BusinessException("密码已变更，请使用新密码重新登录");
        }
    }

    /**
     * 从当前请求的 Authorization 中读取令牌签发时间
     *
     * @return 签发时间（毫秒），无令牌或无法解析时返回 null
     */
    private Long readTokenIssuedAtMillis() {
        String token = userHolder.getCurrentToken();
        if (!StringUtils.hasText(token)) {
            return null;
        }
        try {
            JSONObject payload = new JSONObject(jwtComponent.defaultRsaVerify(token));
            Long iat = payload.getLong("iat");
            if (iat == null) {
                return null;
            }
            // 标准 iat 为秒；极少数实现用毫秒，做个量级判断避免误判
            return iat > 10_000_000_000L ? iat : iat * 1000L;
        } catch (Exception e) {
            // 令牌有效性已由 UserHolder 校验，这里失败只说明缺 iat 或已过期，按放行处理
            log.debug("读取令牌签发时间失败：{}", e.getMessage());
            return null;
        }
    }

    private void validateGender(Byte gender) {
        if (gender == null || gender < 0 || gender > GENDER_MAX) {
            throw new BusinessException("性别取值不合法");
        }
    }

    private boolean isSuperAdmin(Employee employee) {
        return isFlagOn(employee.getAdministratorFlag());
    }

    private boolean isFlagOn(Byte flag) {
        return flag != null && flag == 1;
    }

    /**
     * 实体转视图对象，密码等敏感字段不外泄
     */
    private ProfileVO toProfileVO(Employee employee) {
        ProfileVO vo = new ProfileVO();
        vo.setEmployeeId(employee.getEmployeeId());
        vo.setLoginName(employee.getLoginName());
        vo.setActualName(employee.getActualName());
        vo.setGender(employee.getGender());
        vo.setPhone(employee.getPhone());
        vo.setDepartmentId(employee.getDepartmentId());
        vo.setEnterpriseId(employee.getEnterpriseId());
        vo.setRemark(employee.getRemark());
        vo.setCreateTime(employee.getCreateTime());
        vo.setUpdateTime(employee.getUpdateTime());
        return vo;
    }
}
