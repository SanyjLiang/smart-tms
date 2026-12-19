package com.zeroone.star.employee.components;

import org.springframework.security.crypto.bcrypt.BCryptPasswordEncoder;
import org.springframework.stereotype.Component;

/**
 * <p>
 * 描述：员工登录密码的哈希与校验组件。
 * </p>
 * <p>
 * 数据库 t_employee.login_pwd 保存的是 BCrypt 哈希（种子数据为 $2a$10$...），
 * 因此新增员工、重置密码必须写入同格式哈希，不能写明文或 MD5。
 * BCryptPasswordEncoder 本身线程安全，这里复用一个实例即可。
 * </p>
 */
@Component
public class PasswordComponent {

    /**
     * 使用 Spring Security 默认强度（10）的 BCrypt 编码器。
     */
    private static final BCryptPasswordEncoder PASSWORD_ENCODER = new BCryptPasswordEncoder();

    /**
     * 生成 BCrypt 哈希。
     *
     * @param rawPassword 明文密码
     * @return $2a$ 开头的 BCrypt 哈希
     */
    public String encode(String rawPassword) {
        return PASSWORD_ENCODER.encode(rawPassword);
    }

    /**
     * 校验明文密码与哈希是否匹配。
     *
     * @param rawPassword     明文密码
     * @param encodedPassword 数据库中的 BCrypt 哈希
     * @return 匹配返回 true
     */
    public boolean matches(String rawPassword, String encodedPassword) {
        return rawPassword != null
                && encodedPassword != null
                && PASSWORD_ENCODER.matches(rawPassword, encodedPassword);
    }
}
