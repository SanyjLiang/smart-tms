package com.zeroone.star.project.service.impl;

import cn.hutool.core.bean.BeanUtil;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerAddDTO;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerDTO;
import com.zeroone.star.project.entity.CustomsBrokerDo;
import com.zeroone.star.project.mapper.CustomsBrokerMapper;
import com.zeroone.star.project.query.j3.customsbroker.CustomsBrokerQuery;
import com.zeroone.star.project.service.CustomsBrokerService;
import com.zeroone.star.project.util.BusinessMaterialHelper;
import com.zeroone.star.project.vo.j3.customsbroker.CustomsBrokerVO;
import org.springframework.beans.BeanUtils;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;

/**
 * 报关行服务实现类
 * author: 祝鸣泽
 */
@Service
public class CustomsBrokerServiceImpl extends ServiceImpl<CustomsBrokerMapper, CustomsBrokerDo> implements CustomsBrokerService {

    private static final long MAX_PAGE_SIZE = 100L;

    @Autowired(required = false)
    private UserHolder userHolder;

    @Override
    public PageDTO<CustomsBrokerVO> queryCustomsBrokerList(CustomsBrokerQuery query) {
        if (query == null) {
            query = new CustomsBrokerQuery();
        }
        BusinessMaterialHelper.validateDateRange(query.getCreateTimeBegin(), query.getCreateTimeEnd());
        BusinessMaterialHelper.validateBinaryFlag(query.getDisabledFlag(), "禁用状态");

        if (query.getPageIndex() < 1) {
            query.setPageIndex(1);
        }
        if (query.getPageSize() < 1) {
            query.setPageSize(10);
        }
        if (query.getPageSize() > MAX_PAGE_SIZE) {
            query.setPageSize(MAX_PAGE_SIZE);
        }
        if (query.getKeyword() != null) {
            query.setKeyword(query.getKeyword().trim());
        }

        Page<CustomsBrokerDo> page = new Page<>(query.getPageIndex(), query.getPageSize());
        IPage<CustomsBrokerDo> result = baseMapper.selectPageByCondition(page, query);
        List<CustomsBrokerVO> rows = result.getRecords().stream()
                .map(item -> BeanUtil.copyProperties(item, CustomsBrokerVO.class))
                .toList();
        return new PageDTO<>(result.getCurrent(), result.getSize(), result.getTotal(), result.getPages(), rows);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addCustomsBroker(CustomsBrokerAddDTO dto) {
        String code = dto.getCustomsBrokerCode().trim();
        String shortName = dto.getCustomsBrokerShortName().trim();
        int disabledFlag = dto.getDisabledFlag() == null ? 0 : dto.getDisabledFlag();
        BusinessMaterialHelper.validateBinaryFlag(disabledFlag, "禁用状态");

        Long count = baseMapper.selectCountByCode(code);
        if (count != null && count > 0) {
            throw new IllegalArgumentException("报关行编号已存在：" + code);
        }

        CustomsBrokerDo entity = BeanUtil.copyProperties(dto, CustomsBrokerDo.class);
        entity.setCustomsBrokerCode(code);
        entity.setCustomsBrokerShortName(shortName);
        entity.setDisabledFlag(disabledFlag);
        entity.setDeletedFlag(0);

        UserDTO currentUser = BusinessMaterialHelper.getCurrentUserSafely(userHolder);
        entity.setCreateUserId(BusinessMaterialHelper.resolveUserId(currentUser));
        entity.setCreateUserName(BusinessMaterialHelper.resolveUserName(currentUser));

        LocalDateTime now = LocalDateTime.now();
        entity.setCreateTime(now);
        entity.setUpdateTime(now);

        if (!save(entity)) {
            return null;
        }
        return entity.getCustomsBrokerId();
    }

    /**
     * 修改报关行
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long modifyCustomsBroker(CustomsBrokerDTO dto) {
        CustomsBrokerDo old = getById(dto.getCustomsBrokerId());
        if (old == null) {
            throw new IllegalArgumentException("报关行不存在或已删除：" + dto.getCustomsBrokerId());
        }

        String code = dto.getCustomsBrokerCode().trim();
        String shortName = dto.getCustomsBrokerShortName().trim();
        int disabledFlag = dto.getDisabledFlag() == null ? old.getDisabledFlag() : dto.getDisabledFlag();
        BusinessMaterialHelper.validateBinaryFlag(disabledFlag, "禁用状态");

        Long duplicateCount = baseMapper.selectCountByCodeExcludeId(code, dto.getCustomsBrokerId());
        if (duplicateCount != null && duplicateCount > 0) {
            throw new IllegalArgumentException("报关行编号已存在：" + code);
        }

        CustomsBrokerDo entity = new CustomsBrokerDo();
        BeanUtils.copyProperties(dto, entity);
        entity.setCustomsBrokerCode(code);
        entity.setCustomsBrokerShortName(shortName);
        entity.setDisabledFlag(disabledFlag);
        entity.setDeletedFlag(old.getDeletedFlag());
        entity.setCreateUserId(old.getCreateUserId());
        entity.setCreateUserName(old.getCreateUserName());
        entity.setCreateTime(old.getCreateTime());
        entity.setUpdateTime(LocalDateTime.now());

        if (!updateById(entity)) {
            throw new IllegalStateException("修改报关行失败：" + dto.getCustomsBrokerId());
        }
        return entity.getCustomsBrokerId();
    }

    /**
     * 删除报关行（逻辑删除）
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public List<Long> removeCustomsBroker(List<Long> ids) {
        if (ids == null || ids.isEmpty()) {
            throw new IllegalArgumentException("请选择要删除的报关行");
        }
        for (Long id : ids) {
            if (id == null || id <= 0) {
                throw new IllegalArgumentException("报关行ID不合法");
            }
        }
        List<Long> uniqueIds = new ArrayList<>(new LinkedHashSet<>(ids));
        List<Long> existIds = listByIds(uniqueIds).stream()
                .map(CustomsBrokerDo::getCustomsBrokerId)
                .toList();
        if (existIds.size() != uniqueIds.size()) {
            throw new IllegalStateException("部分报关行不存在或已被删除，批量删除失败");
        }
        if (!removeByIds(existIds)) {
            throw new IllegalStateException("删除报关行失败");
        }
        return existIds;
    }
}
