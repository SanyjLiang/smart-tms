package com.zeroone.star.j9.transport.waybill.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillVoucherDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillVoucherMapper;
import com.zeroone.star.j9.transport.waybill.service.WaybillVoucherService;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillAccessSupport;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.dto.j9.waybill.voucher.VoucherDTO;
import com.zeroone.star.project.dto.j9.waybill.voucher.VoucherModifyDTO;
import com.zeroone.star.project.vo.j9.waybill.WaybillVoucherVO;
import jakarta.annotation.Resource;
import org.springframework.beans.BeanUtils;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;

/**
 * 运单凭证业务实现。
 */
@Service
public class WaybillVoucherServiceImpl implements WaybillVoucherService {

    /** 装货凭证类型。 */
    private static final int TYPE_LOAD = 1;
    /** 卸货凭证类型。 */
    private static final int TYPE_UNLOAD = 2;

    @Resource
    private WaybillVoucherMapper waybillVoucherMapper;

    @Resource
    private UserHolder userHolder;

    @Resource
    private WaybillAccessSupport waybillAccessSupport;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addVoucher(VoucherDTO voucherDTO) {
        Integer type = voucherDTO.getType();
        if (type == null || (type != TYPE_LOAD && type != TYPE_UNLOAD)) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID, "凭证类型不合法，仅支持 1装货、2卸货");
        }
        WaybillDO waybill = waybillAccessSupport.findWaybill(voucherDTO.getWaybillId());
        Long sameTypeCount = waybillVoucherMapper.selectCount(new LambdaQueryWrapper<WaybillVoucherDO>()
                .eq(WaybillVoucherDO::getWaybillId, voucherDTO.getWaybillId())
                .eq(WaybillVoucherDO::getType, type));
        if (sameTypeCount != null && sameTypeCount > 0) {
            throw new BusinessException(ResultStatus.FAIL, "该运单已存在相同类型的凭证（类型：" + type + "）");
        }

        UserDTO user = currentUser();

        WaybillVoucherDO entity = new WaybillVoucherDO();
        BeanUtils.copyProperties(voucherDTO, entity);
        entity.setCreateUserId(parseUserId(user.getId()));
        entity.setCreateUserName(user.getUsername() == null ? "" : user.getUsername());
        entity.setCreateUserType(user.getUserType() == null ? 0 : user.getUserType());
        entity.setCreateUserTypeDesc(user.getUserTypeDesc() == null ? "" : user.getUserTypeDesc());
        waybillVoucherMapper.insert(entity);

        if (voucherDTO.getPoundListQuantity() != null) {
            updateWaybillPound(waybill.getWaybillId(), waybill.getEnterpriseId(), type, voucherDTO.getPoundListQuantity());
        }
        return entity.getWaybillVoucherId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public boolean modifyVoucher(VoucherModifyDTO voucherModifyDTO) {
        WaybillVoucherDO existing = waybillVoucherMapper.selectById(voucherModifyDTO.getWaybillVoucherId());
        if (existing == null) {
            throw new BusinessException(ResultStatus.FAIL, "凭证不存在：" + voucherModifyDTO.getWaybillVoucherId());
        }
        WaybillDO waybill = waybillAccessSupport.findWaybill(existing.getWaybillId());

        WaybillVoucherDO update = new WaybillVoucherDO();
        BeanUtils.copyProperties(voucherModifyDTO, update);
        if (hasUpdatableField(update)) {
            waybillVoucherMapper.updateById(update);
        }

        if (voucherModifyDTO.getPoundListQuantity() != null) {
            updateWaybillPound(waybill.getWaybillId(), waybill.getEnterpriseId(), existing.getType(), voucherModifyDTO.getPoundListQuantity());
        }
        return true;
    }

    @Override
    public boolean removeVoucher(Long id) {
        WaybillVoucherDO existing = waybillVoucherMapper.selectById(id);
        if (existing == null) {
            throw new BusinessException(ResultStatus.FAIL, "凭证不存在：" + id);
        }
        waybillAccessSupport.findWaybill(existing.getWaybillId());
        return waybillVoucherMapper.deleteById(id) > 0;
    }

    @Override
    public List<WaybillVoucherVO> listByWaybillId(Long waybillId) {
        WaybillDO waybill = waybillAccessSupport.findWaybill(waybillId);
        List<WaybillVoucherDO> voucherList = waybillVoucherMapper.selectList(new LambdaQueryWrapper<WaybillVoucherDO>()
                .eq(WaybillVoucherDO::getWaybillId, waybillId)
                .orderByDesc(WaybillVoucherDO::getCreateTime)
                .orderByDesc(WaybillVoucherDO::getWaybillVoucherId));
        List<WaybillVoucherVO> result = new ArrayList<>(voucherList.size());
        if (voucherList.isEmpty()) {
            return result;
        }
        BigDecimal loadQuantity = waybillVoucherMapper.selectLoadPoundQuantity(waybillId, waybill.getEnterpriseId());
        BigDecimal unloadQuantity = waybillVoucherMapper.selectUnloadPoundQuantity(waybillId, waybill.getEnterpriseId());
        for (WaybillVoucherDO voucher : voucherList) {
            WaybillVoucherVO vo = toVO(voucher);
            if (voucher.getType() != null && voucher.getType() == TYPE_LOAD) {
                vo.setPoundListQuantity(loadQuantity);
            } else if (voucher.getType() != null && voucher.getType() == TYPE_UNLOAD) {
                vo.setPoundListQuantity(unloadQuantity);
            }
            result.add(vo);
        }
        return result;
    }

    @Override
    public WaybillVoucherVO getVoucherDetail(Long waybillVoucherId) {
        WaybillVoucherDO voucher = waybillVoucherMapper.selectById(waybillVoucherId);
        if (voucher == null) {
            throw new BusinessException(ResultStatus.FAIL, "凭证不存在：" + waybillVoucherId);
        }
        WaybillDO waybill = waybillAccessSupport.findWaybill(voucher.getWaybillId());
        WaybillVoucherVO vo = toVO(voucher);
        vo.setPoundListQuantity(selectWaybillPound(waybill.getWaybillId(), waybill.getEnterpriseId(), voucher.getType()));
        return vo;
    }

    private boolean hasUpdatableField(WaybillVoucherDO voucher) {
        return voucher.getAttachment() != null
                || voucher.getSceneAttachment() != null
                || voucher.getPoundListAttachment() != null
                || voucher.getCreateTime() != null
                || voucher.getLocation() != null
                || voucher.getLongitude() != null
                || voucher.getLatitude() != null
                || voucher.getAdcode() != null;
    }

    private UserDTO currentUser() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "请先登录有效企业账号");
        }
        return user;
    }

    private Long parseUserId(String userId) {
        if (userId == null || userId.isBlank()) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "未获取到登录用户ID");
        }
        try {
            return Long.valueOf(userId);
        } catch (NumberFormatException e) {
            throw new BusinessException(ResultStatus.FAIL, "登录用户ID格式不合法：" + userId);
        }
    }

    private BigDecimal selectWaybillPound(Long waybillId, Long enterpriseId, Integer type) {
        if (waybillId == null || enterpriseId == null || type == null) {
            return null;
        }
        return switch (type) {
            case TYPE_LOAD -> waybillVoucherMapper.selectLoadPoundQuantity(waybillId, enterpriseId);
            case TYPE_UNLOAD -> waybillVoucherMapper.selectUnloadPoundQuantity(waybillId, enterpriseId);
            default -> null;
        };
    }

    private void updateWaybillPound(Long waybillId, Long enterpriseId, Integer type, BigDecimal quantity) {
        if (waybillId == null || enterpriseId == null || type == null || quantity == null) {
            return;
        }
        switch (type) {
            case TYPE_LOAD -> waybillVoucherMapper.updateLoadPoundQuantity(waybillId, enterpriseId, quantity);
            case TYPE_UNLOAD -> waybillVoucherMapper.updateUnloadPoundQuantity(waybillId, enterpriseId, quantity);
            default -> {
            }
        }
    }

    private WaybillVoucherVO toVO(WaybillVoucherDO voucher) {
        WaybillVoucherVO vo = new WaybillVoucherVO();
        BeanUtils.copyProperties(voucher, vo);
        return vo;
    }
}