// 输入：请求中的登录凭证、JWT 组件和审批 DAO。
// 输出：当前登录账号对应的员工及企业标识。
// 位置：审批服务的身份解析组件。变更时同步更新本说明及所在目录的 README。
package com.zeroone.star.bizoffice.service.flow;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.bizoffice.dao.flow.ApprovalDao;
import com.zeroone.star.bizoffice.dao.flow.ApprovalDao.EmployeeIdentity;
import com.zeroone.star.project.components.jwt.JwtComponent;
import jakarta.servlet.http.HttpServletRequest;
import java.util.List;
import lombok.RequiredArgsConstructor;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Component;
import org.springframework.util.StringUtils;
import org.springframework.web.server.ResponseStatusException;

@Component
@RequiredArgsConstructor
public class ApprovalActorResolver {
    private final HttpServletRequest request;
    private final JwtComponent jwt;
    private final ApprovalDao dao;

    public EmployeeIdentity currentActor() {
        String authorization = request.getHeader("Authorization");
        if (authorization == null || !authorization.startsWith("Bearer ")) {
            throw new ResponseStatusException(HttpStatus.UNAUTHORIZED, "请先登录");
        }
        String loginName;
        try {
            loginName = JSONUtil.parseObj(jwt.defaultRsaVerify(authorization.substring(7))).getStr("sub");
        } catch (Exception e) {
            throw new ResponseStatusException(HttpStatus.UNAUTHORIZED, "登录凭证无效");
        }
        if (!StringUtils.hasText(loginName)) {
            throw new ResponseStatusException(HttpStatus.UNAUTHORIZED, "登录凭证缺少账号");
        }

        List<EmployeeIdentity> employees = dao.findActiveEmployees(loginName);
        if (employees.size() != 1) {
            throw new ResponseStatusException(HttpStatus.FORBIDDEN, "当前账号无法唯一对应到在职员工");
        }
        return employees.get(0);
    }
}
