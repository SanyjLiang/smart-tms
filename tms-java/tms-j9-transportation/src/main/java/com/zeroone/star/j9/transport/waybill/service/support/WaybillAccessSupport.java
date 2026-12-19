package com.zeroone.star.j9.transport.waybill.service.support;

import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Component;

import java.util.List;

/** 回单、路线、完成运输共同使用的企业权限与主运单锁。 */
@Component
@RequiredArgsConstructor
public class WaybillAccessSupport {
    private final WaybillMapper waybillMapper;
    private final UserHolder userHolder;

    /** 校验登录用户并返回所属企业ID，供新增运单等企业隔离场景使用。 */
    public Long requireEnterpriseId() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "请先登录有效企业账号");
        }
        return user.getEnterpriseId();
    }

    /** 必须在调用方Service事务中执行；数据库异常统一交给全局处理。 */
    public WaybillDO lockWaybill(Long waybillId) {
        Long enterpriseId = requireEnterpriseId();
        WaybillDO waybill = waybillMapper.selectForUpdate(waybillId, enterpriseId);
        if (waybill == null) {
            throw new BusinessException(ResultStatus.FAIL, "运单不存在或无权访问");
        }
        return waybill;
    }

    /** 只读场景使用：校验登录与企业归属，但不锁行。 */
    public WaybillDO findWaybill(Long waybillId) {
        Long enterpriseId = requireEnterpriseId();
        WaybillDO waybill = waybillMapper.selectByEnterprise(waybillId, enterpriseId);
        if (waybill == null) {
            throw new BusinessException(ResultStatus.FAIL, "运单不存在或无权访问");
        }
        return waybill;
    }


    public static void requireStatus(WaybillDO waybill, List<Integer> allowed, String message) {
        if (!allowed.contains(waybill.getWaybillStatus())) {
            throw new BusinessException(ResultStatus.FAIL, message);
        }
    }

    public static void requireUpdated(int affectedRows) {
        if (affectedRows != 1) {
            throw new BusinessException(ResultStatus.FAIL, "运单状态已变化，请刷新后重试");
        }
    }
}
