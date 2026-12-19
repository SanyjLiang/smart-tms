package com.zeroone.star.project.service.impl;

import cn.hutool.core.bean.BeanUtil;
import cn.hutool.core.util.StrUtil;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.yard.YardAddDTO;
import com.zeroone.star.project.dto.j3.yard.YardDTO;
import com.zeroone.star.project.entity.YardDO;
import com.zeroone.star.project.mapper.YardMapper;
import com.zeroone.star.project.query.j3.yard.YardQuery;
import com.zeroone.star.project.service.IYardService;
import com.zeroone.star.project.util.BusinessMaterialHelper;
import com.zeroone.star.project.vo.j3.yard.YardNameVO;
import com.zeroone.star.project.vo.j3.yard.YardVO;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;

/**
 * <p>
 * 堆场 服务实现类
 * </p>
 * @author zhaoyixi
 * @since 2026-11-24
 */
@Service
public class YardServiceImpl extends ServiceImpl<YardMapper, YardDO> implements IYardService {

    @Autowired(required = false)
    private UserHolder userHolder;

    @Override
    public List<YardNameVO> listNames() {
        List<YardDO> list = lambdaQuery()
                .select(YardDO::getYardId, YardDO::getYardName, YardDO::getYardCode)
                .eq(YardDO::getDisabledFlag, 0)
                .orderByAsc(YardDO::getYardName)
                .list();
        return list.stream().map(item -> {
            YardNameVO vo = new YardNameVO();
            vo.setYardId(item.getYardId());
            vo.setYardName(item.getYardName());
            vo.setYardCode(item.getYardCode());
            return vo;
        }).toList();
    }

    @Override
    public PageDTO<YardVO> pageList(YardQuery query) {
        BusinessMaterialHelper.validateDateRange(query.getCreateTimeBegin(), query.getCreateTimeEnd());
        BusinessMaterialHelper.validateBinaryFlag(query.getDisabledFlag(), "禁用状态");

        Page<YardDO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        String keyword = query.getKeyword() == null ? null : query.getKeyword().trim();

        LambdaQueryWrapper<YardDO> wrapper = Wrappers.<YardDO>lambdaQuery()
                .select(YardDO::getYardId, YardDO::getYardName, YardDO::getYardCode,
                        YardDO::getProvince, YardDO::getProvinceName,
                        YardDO::getCity, YardDO::getCityName,
                        YardDO::getDistrict, YardDO::getDistrictName,
                        YardDO::getAddress, YardDO::getContact, YardDO::getContactPhone,
                        YardDO::getDisabledFlag, YardDO::getCreateUserName, YardDO::getCreateTime)
                .eq(query.getDisabledFlag() != null, YardDO::getDisabledFlag, query.getDisabledFlag())
                .ge(query.getCreateTimeBegin() != null, YardDO::getCreateTime,
                        query.getCreateTimeBegin() == null ? null : query.getCreateTimeBegin().atStartOfDay())
                .lt(query.getCreateTimeEnd() != null, YardDO::getCreateTime,
                        query.getCreateTimeEnd() == null ? null : query.getCreateTimeEnd().plusDays(1).atStartOfDay())
                .and(StrUtil.isNotBlank(keyword), item -> item
                        .like(YardDO::getYardName, keyword).or()
                        .like(YardDO::getYardCode, keyword).or()
                        .like(YardDO::getCreateUserName, keyword))
                .orderByDesc(YardDO::getCreateTime);

        Page<YardDO> result = page(page, wrapper);
        return BusinessMaterialHelper.ensureRowsNotNull(
                PageDTO.create(result, item -> BeanUtil.copyProperties(item, YardVO.class)));
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addYard(YardAddDTO dto) {
        String name = dto.getYardName().trim();
        String code = dto.getYardCode().trim();
        int disabledFlag = dto.getDisabledFlag() == null ? 0 : dto.getDisabledFlag();
        BusinessMaterialHelper.validateBinaryFlag(disabledFlag, "禁用状态");

        if (countByCode(code, null) > 0) {
            throw new IllegalArgumentException("堆场编号已存在：" + code);
        }
        if (countByName(name, null) > 0) {
            throw new IllegalArgumentException("堆场名称已存在：" + name);
        }

        UserDTO user = BusinessMaterialHelper.getCurrentUserSafely(userHolder);
        LocalDateTime now = LocalDateTime.now();

        YardDO entity = BeanUtil.copyProperties(dto, YardDO.class);
        entity.setYardName(name)
                .setYardCode(code)
                .setDisabledFlag(disabledFlag)
                .setDeletedFlag(0)
                .setEnterpriseId(BusinessMaterialHelper.resolveEnterpriseId(user))
                .setCreateUserId(BusinessMaterialHelper.resolveUserId(user))
                .setCreateUserName(BusinessMaterialHelper.resolveUserName(user))
                .setCreateTime(now)
                .setUpdateTime(now);
        if (!save(entity)) {
            throw new IllegalStateException("新增堆场失败");
        }
        return entity.getYardId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long modifyYard(YardDTO dto) {
        YardDO old = getById(dto.getYardId());
        if (old == null) {
            throw new IllegalArgumentException("堆场不存在或已删除：" + dto.getYardId());
        }

        String name = dto.getYardName().trim();
        String code = dto.getYardCode().trim();
        int disabledFlag = dto.getDisabledFlag() == null ? old.getDisabledFlag() : dto.getDisabledFlag();
        BusinessMaterialHelper.validateBinaryFlag(disabledFlag, "禁用状态");

        if (countByCode(code, dto.getYardId()) > 0) {
            throw new IllegalArgumentException("堆场编号已存在：" + code);
        }
        if (countByName(name, dto.getYardId()) > 0) {
            throw new IllegalArgumentException("堆场名称已存在：" + name);
        }

        YardDO entity = BeanUtil.copyProperties(dto, YardDO.class);
        entity.setYardName(name)
                .setYardCode(code)
                .setDisabledFlag(disabledFlag)
                .setEnterpriseId(old.getEnterpriseId())
                .setCreateUserId(old.getCreateUserId())
                .setCreateUserName(old.getCreateUserName())
                .setCreateTime(old.getCreateTime())
                .setUpdateTime(LocalDateTime.now());
        if (!updateById(entity)) {
            throw new IllegalStateException("修改堆场失败：" + dto.getYardId());
        }
        return dto.getYardId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public List<Long> removeYards(List<Long> ids) {
        if (ids == null || ids.isEmpty()) {
            throw new IllegalArgumentException("请选择要删除的堆场");
        }
        for (Long id : ids) {
            if (id == null || id <= 0) {
                throw new IllegalArgumentException("堆场ID不合法");
            }
        }
        List<Long> uniqueIds = new ArrayList<>(new LinkedHashSet<>(ids));
        List<Long> existIds = listByIds(uniqueIds).stream()
                .map(YardDO::getYardId)
                .toList();
        if (existIds.size() != uniqueIds.size()) {
            throw new IllegalStateException("部分堆场不存在或已被删除，批量删除失败");
        }
        if (!removeByIds(existIds)) {
            throw new IllegalStateException("删除堆场失败");
        }
        return existIds;
    }

    private long countByCode(String yardCode, Long excludeId) {
        return lambdaQuery()
                .eq(YardDO::getYardCode, yardCode)
                .ne(excludeId != null, YardDO::getYardId, excludeId)
                .count();
    }

    private long countByName(String yardName, Long excludeId) {
        return lambdaQuery()
                .eq(YardDO::getYardName, yardName)
                .ne(excludeId != null, YardDO::getYardId, excludeId)
                .count();
    }
}
