package com.zeroone.star.project.service.impl;

import cn.hutool.core.bean.BeanUtil;
import cn.hutool.core.collection.CollUtil;
import cn.hutool.core.util.StrUtil;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.cabinet.CabinetAddDTO;
import com.zeroone.star.project.dto.j3.cabinet.CabinetDTO;
import com.zeroone.star.project.entity.CabinetDO;
import com.zeroone.star.project.mapper.CabinetMapper;
import com.zeroone.star.project.query.j3.cabinet.CabinetQuery;
import com.zeroone.star.project.service.CabinetService;
import com.zeroone.star.project.util.BusinessMaterialHelper;
import com.zeroone.star.project.vo.j3.cabinet.CabinetNameVO;
import com.zeroone.star.project.vo.j3.cabinet.CabinetVO;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.Collections;
import java.util.LinkedHashSet;
import java.util.List;

@Service
public class CabinetServiceImpl extends ServiceImpl<CabinetMapper, CabinetDO> implements CabinetService {

    private static final BigDecimal MAX_TARE = new BigDecimal("99999999.99");

    @Autowired(required = false)
    private UserHolder userHolder;

    @Override
    public List<CabinetNameVO> queryCabinetList() {
        return lambdaQuery()
                .select(CabinetDO::getCabinetId, CabinetDO::getCabinetName)
                .eq(CabinetDO::getDisabledFlag, 0)
                .orderByAsc(CabinetDO::getCabinetId)
                .list()
                .stream()
                .map(cabinet -> {
                    CabinetNameVO cabinetNameVO = new CabinetNameVO();
                    cabinetNameVO.setCabinetId(cabinet.getCabinetId());
                    cabinetNameVO.setCabinetName(cabinet.getCabinetName());
                    return cabinetNameVO;
                }).toList();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public List<Long> removeCabinets(List<Long> ids) {
        if (CollUtil.isEmpty(ids)) {
            throw new IllegalArgumentException("请选择要删除的柜型");
        }
        for (Long id : ids) {
            if (id == null || id <= 0) {
                throw new IllegalArgumentException("柜型ID不合法");
            }
        }
        List<Long> distinctIds = new ArrayList<>(new LinkedHashSet<>(ids));

        // 只处理存在且未删除的柜型（deleted_flag = 0 由 @TableLogic 自动追加）
        List<Long> existingIds = lambdaQuery()
                .select(CabinetDO::getCabinetId)
                .in(CabinetDO::getCabinetId, distinctIds)
                .list()
                .stream()
                .map(CabinetDO::getCabinetId)
                .toList();
        if (CollUtil.isEmpty(existingIds)) {
            return Collections.emptyList();
        }

        // 被订单引用的柜型不允许删除
        long refCount = baseMapper.countOrderRefs(existingIds);
        if (refCount > 0) {
            throw new IllegalStateException("有 " + refCount + " 个柜型已被订单引用，不能删除");
        }

        // 逻辑删除：@TableLogic 会把 removeByIds 翻译成 UPDATE ... SET deleted_flag = 1
        removeByIds(existingIds);
        return existingIds;
    }

    @Override
    public PageDTO<CabinetVO> pageList(CabinetQuery query) {
        BusinessMaterialHelper.validateDateRange(query.getCreateTimeBegin(), query.getCreateTimeEnd());
        BusinessMaterialHelper.validateBinaryFlag(query.getDisabledFlag(), "禁用状态");

        Page<CabinetDO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        String keyword = query.getKeyword() == null ? null : query.getKeyword().trim();
        Long keywordId = BusinessMaterialHelper.tryParsePositiveLong(keyword);

        Page<CabinetDO> result = lambdaQuery()
                .and(StrUtil.isNotBlank(keyword), w -> w
                        .like(CabinetDO::getCabinetName, keyword)
                        .or()
                        .like(CabinetDO::getCreateUserName, keyword)
                        .or(keywordId != null, w2 -> w2.eq(CabinetDO::getCabinetId, keywordId)))
                .ge(query.getCreateTimeBegin() != null,
                        CabinetDO::getCreateTime,
                        query.getCreateTimeBegin() == null ? null : query.getCreateTimeBegin().atStartOfDay())
                .lt(query.getCreateTimeEnd() != null,
                        CabinetDO::getCreateTime,
                        query.getCreateTimeEnd() == null ? null : query.getCreateTimeEnd().plusDays(1).atStartOfDay())
                .eq(query.getDisabledFlag() != null, CabinetDO::getDisabledFlag, query.getDisabledFlag())
                .orderByDesc(CabinetDO::getCreateTime)
                .page(page);

        return BusinessMaterialHelper.ensureRowsNotNull(PageDTO.create(result, CabinetVO::new));
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addCabinet(CabinetAddDTO dto) {
        String name = dto.getCabinetName().trim();
        validateTare(dto.getTare());
        int defaultFlag = dto.getDefaultFlag() == null ? 0 : dto.getDefaultFlag();
        int disabledFlag = dto.getDisabledFlag() == null ? 0 : dto.getDisabledFlag();
        BusinessMaterialHelper.validateBinaryFlag(defaultFlag, "默认状态");
        BusinessMaterialHelper.validateBinaryFlag(disabledFlag, "禁用状态");

        if (countByName(name, null) > 0) {
            throw new IllegalArgumentException("柜型名称已存在：" + name);
        }
        if (defaultFlag == 1) {
            resetOtherDefaultFlag(null);
        }

        UserDTO user = BusinessMaterialHelper.getCurrentUserSafely(userHolder);
        LocalDateTime now = LocalDateTime.now();

        CabinetDO entity = BeanUtil.copyProperties(dto, CabinetDO.class);
        entity.setCabinetName(name)
                .setDefaultFlag(defaultFlag)
                .setDisabledFlag(disabledFlag)
                .setDeletedFlag(0)
                .setEnterpriseId(BusinessMaterialHelper.resolveEnterpriseId(user))
                .setCreateUserId(BusinessMaterialHelper.resolveUserId(user))
                .setCreateUserName(BusinessMaterialHelper.resolveUserName(user))
                .setCreateTime(now)
                .setUpdateTime(now);
        if (!save(entity)) {
            throw new IllegalStateException("新增柜型失败");
        }
        return entity.getCabinetId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long modifyCabinet(CabinetDTO dto) {
        CabinetDO old = getById(dto.getCabinetId());
        if (old == null) {
            throw new IllegalArgumentException("柜型不存在或已删除：" + dto.getCabinetId());
        }

        String name = dto.getCabinetName().trim();
        validateTare(dto.getTare());
        int defaultFlag = dto.getDefaultFlag() == null ? old.getDefaultFlag() : dto.getDefaultFlag();
        int disabledFlag = dto.getDisabledFlag() == null ? old.getDisabledFlag() : dto.getDisabledFlag();
        BusinessMaterialHelper.validateBinaryFlag(defaultFlag, "默认状态");
        BusinessMaterialHelper.validateBinaryFlag(disabledFlag, "禁用状态");

        if (countByName(name, dto.getCabinetId()) > 0) {
            throw new IllegalArgumentException("柜型名称已存在：" + name);
        }
        if (defaultFlag == 1) {
            resetOtherDefaultFlag(dto.getCabinetId());
        }

        CabinetDO entity = BeanUtil.copyProperties(dto, CabinetDO.class);
        entity.setCabinetName(name)
                .setDefaultFlag(defaultFlag)
                .setDisabledFlag(disabledFlag)
                .setEnterpriseId(old.getEnterpriseId())
                .setCreateUserId(old.getCreateUserId())
                .setCreateUserName(old.getCreateUserName())
                .setCreateTime(old.getCreateTime())
                .setUpdateTime(LocalDateTime.now());
        if (!updateById(entity)) {
            throw new IllegalStateException("修改柜型失败：" + dto.getCabinetId());
        }
        return dto.getCabinetId();
    }

    private void validateTare(BigDecimal tare) {
        if (tare == null) {
            throw new IllegalArgumentException("柜型皮重不能为空");
        }
        if (tare.compareTo(BigDecimal.ZERO) < 0) {
            throw new IllegalArgumentException("柜型皮重不能小于0");
        }
        if (tare.scale() > 2 || tare.compareTo(MAX_TARE) > 0) {
            throw new IllegalArgumentException("柜型皮重超出允许范围（最大99999999.99，最多2位小数）");
        }
    }

    private void resetOtherDefaultFlag(Long excludeId) {
        lambdaUpdate()
                .eq(CabinetDO::getDefaultFlag, 1)
                .ne(excludeId != null, CabinetDO::getCabinetId, excludeId)
                .set(CabinetDO::getDefaultFlag, 0)
                .set(CabinetDO::getUpdateTime, LocalDateTime.now())
                .update();
    }

    private long countByName(String cabinetName, Long excludeId) {
        return lambdaQuery()
                .eq(CabinetDO::getCabinetName, cabinetName)
                .ne(excludeId != null, CabinetDO::getCabinetId, excludeId)
                .count();
    }
}
