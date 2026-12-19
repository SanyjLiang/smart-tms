package com.zeroone.star.j8.receivable.service;

import cn.hutool.json.JSONObject;
import cn.hutool.json.JSONUtil;
import com.zeroone.star.j8.receivable.entity.RocOperator;
import com.zeroone.star.j8.receivable.mapper.ReceiveOrderMapper;
import com.zeroone.star.project.components.jwt.JwtComponent;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.enums.ResultStatus;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Component;
import org.springframework.util.StringUtils;

import java.util.List;

@Component
@RequiredArgsConstructor
public class RocAccess {
    public static final String QUERY = "receiveOrderCheck:query";
    public static final String CONFIRM = "receiveOrderCheck:confirmCheck";
    public static final String VOID = "receiveOrderCheck:cancel";

    private final UserHolder userHolder;
    private final JwtComponent jwtComponent;
    private final ReceiveOrderMapper mapper;

    public RocOperator require(String permission) {
        JSONObject claims = verifiedClaims();
        Long tokenUserId = claims.getLong("id");
        String loginName = claims.getStr("sub");
        if (tokenUserId == null || tokenUserId <= 0 || !StringUtils.hasText(loginName)) {
            throw unauthorized();
        }

        Integer userType = claims.getInt("userType");
        if (userType != null && userType != 1) {
            throw forbidden();
        }
        List<RocOperator> operators = mapper.findOperators(loginName, claims.getLong("enterpriseId"), tokenUserId);
        // 旧版凭证只包含登录账号及认证系统的用户 ID。只有唯一匹配时才按登录账号确定员工。
        RocOperator operator = operators.stream().filter(item -> tokenUserId.equals(item.employeeId()))
                .findFirst().orElseGet(() -> operators.size() == 1 ? operators.get(0) : null);
        if (operator == null || !operator.active() || operator.enterpriseId() <= 0) {
            throw forbidden();
        }
        if (!Integer.valueOf(1).equals(operator.administratorFlag())
                && !mapper.hasPermission(operator.employeeId(), operator.enterpriseId(), permission)) {
            throw forbidden();
        }
        return operator;
    }

    private JSONObject verifiedClaims() {
        String token = userHolder.getCurrentToken();
        if (!StringUtils.hasText(token)) {
            throw unauthorized();
        }
        try {
            return JSONUtil.parseObj(jwtComponent.defaultRsaVerify(token));
        } catch (Exception exception) {
            throw unauthorized();
        }
    }

    private static RocException unauthorized() {
        return new RocException(ResultStatus.UNAUTHORIZED, ResultStatus.UNAUTHORIZED.getMessage());
    }

    private static RocException forbidden() {
        return new RocException(ResultStatus.FORBIDDEN, ResultStatus.FORBIDDEN.getMessage());
    }
}
