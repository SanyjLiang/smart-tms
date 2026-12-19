package com.zeroone.star.oilcard.service;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.project.components.jwt.JwtComponent;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.oilcard.service.impl.OilCardService;
import lombok.RequiredArgsConstructor;
import org.springframework.jdbc.core.namedparam.NamedParameterJdbcTemplate;
import org.springframework.stereotype.Component;
import org.springframework.util.StringUtils;

import java.util.Map;

/**
 * <p>
 * 描述：油卡模块当前操作人获取实现（合并后恢复）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 */
@Component
@RequiredArgsConstructor
public class OilCardAccessImpl implements OilCardAccess {

    private final UserHolder userHolder;
    private final JwtComponent jwtComponent;
    private final NamedParameterJdbcTemplate jdbc;

    @Override
    public Operator currentOperator() {
        String token = userHolder.getCurrentToken();
        if (!StringUtils.hasText(token)) {
            throw new OilCardService.RechargeException("用户未登录");
        }

        long userId;
        String username;
        try {
            var claims = JSONUtil.parseObj(jwtComponent.defaultRsaVerify(token));
            userId = Long.parseLong(claims.getStr("id"));
            username = claims.getStr("sub");
        } catch (Exception e) {
            throw new OilCardService.RechargeException("登录凭证无效");
        }
        if (userId <= 0 || !StringUtils.hasText(username)) {
            throw new OilCardService.RechargeException("登录凭证缺少有效用户信息");
        }

        var enterprises = jdbc.queryForList("""
                SELECT enterprise_id FROM t_employee
                WHERE employee_id = :id AND login_name = :username
                  AND deleted_flag = 0 AND disabled_flag = 0 AND leave_flag = 0
                """, Map.of("id", userId, "username", username), Long.class);
        if (enterprises.size() != 1 || enterprises.get(0) == null || enterprises.get(0) <= 0) {
            throw new OilCardService.RechargeException("当前账号没有有效的所属公司");
        }
        return new Operator(enterprises.get(0), userId, username);
    }
}
