package com.zeroone.star.j9.transport.waybill.service.support;

import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.j9.transport.order.entity.OrderDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Component;

/** 统一校验可信企业身份，并按订单后运单顺序加锁。 */
@Component
@RequiredArgsConstructor
public class WaybillOperationSupport {

    private final UserHolder userHolder;
    private final WaybillMapper waybillMapper;

    /** 每次写操作只读取、校验一次登录身份，随后按订单、运单顺序加锁。 */
    public LockedOperation lockOrderAndWaybill(Long waybillId) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "请先登录有效企业账号");
        }
        long operatorId;
        try {
            operatorId = Long.parseLong(user.getId());
        } catch (NumberFormatException exception) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "登录用户信息无效");
        }
        if (operatorId <= 0 || user.getUsername() == null || user.getUsername().isBlank()) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "登录用户信息不完整");
        }
        Long enterpriseId = user.getEnterpriseId();
        WaybillDO firstRead = waybillMapper.selectOperationWaybill(waybillId, enterpriseId);
        if (firstRead == null) {
            throw new BusinessException(ResultStatus.FAIL, "运单不存在或无权访问");
        }
        OrderDO order = waybillMapper.selectOrderForUpdate(firstRead.getOrderId(), enterpriseId);
        if (order == null || Boolean.TRUE.equals(order.getDeletedFlag())) {
            throw new BusinessException(ResultStatus.FAIL, "关联订单不存在或已删除");
        }
        WaybillDO waybill = waybillMapper.selectWaybillForUpdate(waybillId, enterpriseId);
        if (waybill == null || !firstRead.getOrderId().equals(waybill.getOrderId())) {
            throw new BusinessException(ResultStatus.FAIL, "运单关联信息已变化，请刷新后重试");
        }
        if (!enterpriseId.equals(order.getEnterpriseId())) {
            throw new BusinessException(ResultStatus.FAIL, "关联订单不存在或无权访问");
        }
        return new LockedOperation(order, waybill, user, operatorId);
    }

    /** 复用本次已验证的身份与加锁结果，不重复转换ID或再次读取登录上下文。 */
    public record LockedOperation(OrderDO order, WaybillDO waybill, UserDTO user, long operatorId) {
    }
}
