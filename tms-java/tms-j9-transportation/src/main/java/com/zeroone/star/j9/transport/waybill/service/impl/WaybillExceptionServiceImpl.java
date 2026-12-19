package com.zeroone.star.j9.transport.waybill.service.impl;

import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.j9.transport.waybill.entity.WaybillExceptionDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillExceptionMapper;
import com.zeroone.star.j9.transport.waybill.service.WaybillExceptionService;
import com.zeroone.star.project.dto.j9.waybill.WaybillExceptionAddDTO;
import com.zeroone.star.project.query.j9.waybill.WaybillExceptionQuery;
import com.zeroone.star.project.vo.j9.waybill.WaybillExceptionVO;
import jakarta.validation.ConstraintViolationException;
import jakarta.validation.Validator;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.List;

@Service
@RequiredArgsConstructor
public class WaybillExceptionServiceImpl implements WaybillExceptionService {

    private final WaybillExceptionMapper exceptionMapper;
    private final UserHolder userHolder;
    private final Validator validator;

    @Override
    @Transactional(readOnly = true)
    public List<WaybillExceptionVO> getExceptionListByWaybillId(
            WaybillExceptionQuery query) {
        validate(query);
        UserDTO user = requireUser();
        requireWaybill(query.getWaybillId(), user.getEnterpriseId());

        return exceptionMapper.selectExceptionList(
                query.getWaybillId(), user.getEnterpriseId());
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addWaybillException(WaybillExceptionAddDTO dto) {
        validate(dto);
        UserDTO user = requireUser();
        requireWaybill(dto.getWaybillId(), user.getEnterpriseId());

        // 创建人信息从当前登录身份获取。
        if (user.getUserType() == null
                || !StringUtils.hasText(user.getUsername())) {
            throw new BusinessException(
                    ResultStatus.UNAUTHORIZED,
                    "调用身份缺少创建人类型或姓名");
        }

        Long creatorId;
        try {
            creatorId = Long.valueOf(user.getId());
        } catch (NumberFormatException exception) {
            throw new BusinessException(
                    ResultStatus.UNAUTHORIZED,
                    "调用身份缺少有效的创建人ID");
        }

        WaybillExceptionDO entity = new WaybillExceptionDO();
        entity.setWaybillId(dto.getWaybillId());
        entity.setExceptionType(dto.getExceptionType());
        entity.setExceptionMessage(dto.getExceptionMessage());
        entity.setDeletedFlag(0);
        entity.setCreateUserType(user.getUserType());
        entity.setCreateUserId(creatorId);
        entity.setCreateUserName(user.getUsername());

        LocalDateTime now = LocalDateTime.now();
        entity.setCreateTime(now);
        entity.setUpdateTime(now);

        // BaseMapper 在执行 INSERT 前分配 ASSIGN_ID 主键。
        if (exceptionMapper.insert(entity) != 1) {
            throw new BusinessException(
                    ResultStatus.FAIL, "新增运单异常失败");
        }

        return entity.getExceptionId();
    }

    private void requireWaybill(Long waybillId, Long enterpriseId) {
        if (exceptionMapper.countAccessibleWaybill(
                waybillId, enterpriseId) == 0) {
            throw new BusinessException(
                    ResultStatus.FAIL,
                    "运单不存在或不属于当前企业");
        }
    }

    private <T> void validate(T value) {
        if (value == null) {
            throw new BusinessException(
                    ResultStatus.PARAMS_INVALID,
                    "请求参数不能为空");
        }

        var violations = validator.validate(value);
        if (!violations.isEmpty()) {
            throw new ConstraintViolationException(violations);
        }
    }

    private UserDTO requireUser() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null) {
            throw new BusinessException(
                    ResultStatus.UNAUTHORIZED, "请先登录");
        }
        if (user.getEnterpriseId() == null) {
            throw new BusinessException(
                    ResultStatus.FORBIDDEN,
                    "当前账号缺少企业信息");
        }
        return user;
    }
}