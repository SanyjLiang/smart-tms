package com.zeroone.star.bizoffice.service.enterprise;

import com.zeroone.star.bizoffice.dao.flow.ApprovalDao;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import lombok.RequiredArgsConstructor;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;
import org.springframework.web.server.ResponseStatusException;

/**
 * <p>
 * 描述：企业业务访问校验，复用审批模块的在职员工查询
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@Service
@RequiredArgsConstructor
public class EnterpriseAccessService {

    private final UserHolder userHolder;
    private final ApprovalDao approvalDao;

    /**
     * 获取登录员工所属企业，不接受前端提供的企业身份
     * @return 当前企业ID
     */
    public Long getCurrentEnterpriseId() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || !StringUtils.hasText(user.getUsername())) {
            throw new ResponseStatusException(HttpStatus.UNAUTHORIZED, "请先登录");
        }
        var employees = approvalDao.findActiveEmployees(user.getUsername());
        if (employees.size() != 1 || employees.get(0).enterpriseId() <= 0) {
            throw new ResponseStatusException(HttpStatus.FORBIDDEN, "当前账号无法唯一对应到在职员工及企业");
        }
        return employees.get(0).enterpriseId();
    }

    /**
     * 校验请求企业是否为当前员工所属企业
     * @param enterpriseId 请求企业ID
     * @return 当前企业ID
     */
    public Long checkEnterprise(Long enterpriseId) {
        if (enterpriseId == null || enterpriseId <= 0) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "企业ID必须大于0");
        }
        Long currentEnterpriseId = getCurrentEnterpriseId();
        if (!currentEnterpriseId.equals(enterpriseId)) {
            throw new ResponseStatusException(HttpStatus.FORBIDDEN, "无权访问其他企业的数据");
        }
        return currentEnterpriseId;
    }
}
