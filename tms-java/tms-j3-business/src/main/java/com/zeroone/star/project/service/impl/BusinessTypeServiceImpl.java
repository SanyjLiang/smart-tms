package com.zeroone.star.project.service.impl;

import cn.hutool.core.bean.BeanUtil;
import cn.hutool.core.util.StrUtil;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.businesstype.BusinessTypeAddDTO;
import com.zeroone.star.project.dto.j3.businesstype.BusinessTypeDTO;
import com.zeroone.star.project.entity.BusinessTypeDo;
import com.zeroone.star.project.mapper.BusinessTypeMapper;
import com.zeroone.star.project.query.j3.businesstype.BusinessTypeQuery;
import com.zeroone.star.project.service.IBusinessTypeService;
import com.zeroone.star.project.util.BusinessMaterialHelper;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeNameVO;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeVO;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Set;

@Service
public class BusinessTypeServiceImpl
        extends ServiceImpl<BusinessTypeMapper, BusinessTypeDo>
        implements IBusinessTypeService {

    private static final Set<Integer> SUPPORTED_TRIP_TYPES = Set.of(1, 2, 3);

    @Autowired(required = false)
    private UserHolder userHolder;

    @Override
    public List<BusinessTypeNameVO> listNames() {
        List<BusinessTypeDo> list = lambdaQuery()
                .select(
                        BusinessTypeDo::getBusinessTypeId,
                        BusinessTypeDo::getBusinessTypeName,
                        BusinessTypeDo::getBusinessTypeCode
                )
                .eq(BusinessTypeDo::getDisabledFlag, 0)
                .orderByAsc(BusinessTypeDo::getBusinessTypeId)
                .list();
        return BeanUtil.copyToList(list, BusinessTypeNameVO.class);
    }

    @Override
    public PageDTO<BusinessTypeVO> pageList(BusinessTypeQuery query) {
        BusinessMaterialHelper.validateDateRange(query.getCreateTimeBegin(), query.getCreateTimeEnd());
        BusinessMaterialHelper.validateBinaryFlag(query.getDisabledFlag(), "禁用状态");
        validateTripType(query.getTripType(), false);

        Page<BusinessTypeDo> page = new Page<>(query.getPageIndex(), query.getPageSize());
        String keyword = query.getKeyword() == null ? null : query.getKeyword().trim();

        Page<BusinessTypeDo> result = lambdaQuery()
                // 关键字（名称 / 业务代码 / 创建人，模糊匹配）
                .and(StrUtil.isNotBlank(keyword), w -> w
                        .like(BusinessTypeDo::getBusinessTypeName, keyword)
                        .or()
                        .like(BusinessTypeDo::getBusinessTypeCode, keyword)
                        .or()
                        .like(BusinessTypeDo::getCreateUserName, keyword))
                // 创建时间范围（LocalDate -> LocalDateTime）
                .ge(query.getCreateTimeBegin() != null,
                        BusinessTypeDo::getCreateTime,
                        query.getCreateTimeBegin() == null ? null : query.getCreateTimeBegin().atStartOfDay())
                .lt(query.getCreateTimeEnd() != null,
                        BusinessTypeDo::getCreateTime,
                        query.getCreateTimeEnd() == null ? null : query.getCreateTimeEnd().plusDays(1).atStartOfDay())
                // 禁用状态与运输类型
                .eq(query.getDisabledFlag() != null, BusinessTypeDo::getDisabledFlag, query.getDisabledFlag())
                .eq(query.getTripType() != null, BusinessTypeDo::getTripType, query.getTripType())
                .orderByDesc(BusinessTypeDo::getCreateTime)
                .page(page);

        return BusinessMaterialHelper.ensureRowsNotNull(PageDTO.create(result, BusinessTypeVO::new));
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long add(BusinessTypeAddDTO dto) {
        String name = dto.getBusinessTypeName().trim();
        String code = dto.getBusinessTypeCode().trim();
        validateTripType(dto.getTripType(), true);
        int defaultFlag = dto.getDefaultFlag() == null ? 0 : dto.getDefaultFlag();
        int disabledFlag = dto.getDisabledFlag() == null ? 0 : dto.getDisabledFlag();
        BusinessMaterialHelper.validateBinaryFlag(defaultFlag, "默认状态");
        BusinessMaterialHelper.validateBinaryFlag(disabledFlag, "禁用状态");

        if (countByCode(code, null) > 0) {
            throw new IllegalArgumentException("业务代码已存在：" + code);
        }
        if (countByName(name, null) > 0) {
            throw new IllegalArgumentException("业务类型名称已存在：" + name);
        }
        if (defaultFlag == 1) {
            resetOtherDefaultFlag(null);
        }

        UserDTO user = BusinessMaterialHelper.getCurrentUserSafely(userHolder);
        LocalDateTime now = LocalDateTime.now();

        BusinessTypeDo entity = BeanUtil.copyProperties(dto, BusinessTypeDo.class);
        entity.setBusinessTypeName(name)
                .setBusinessTypeCode(code)
                .setDefaultFlag(defaultFlag)
                .setDisabledFlag(disabledFlag)
                .setDeletedFlag(0)
                .setEnterpriseId(BusinessMaterialHelper.resolveEnterpriseId(user))
                .setCreateUserId(BusinessMaterialHelper.resolveUserId(user))
                .setCreateUserName(BusinessMaterialHelper.resolveUserName(user))
                .setCreateTime(now)
                .setUpdateTime(now);

        if (!save(entity)) {
            throw new IllegalStateException("新增业务类型失败");
        }
        return entity.getBusinessTypeId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long modify(BusinessTypeDTO dto) {
        BusinessTypeDo old = getById(dto.getBusinessTypeId());
        if (old == null) {
            throw new IllegalArgumentException("数据不存在或已删除：" + dto.getBusinessTypeId());
        }

        String name = dto.getBusinessTypeName().trim();
        String code = dto.getBusinessTypeCode().trim();
        validateTripType(dto.getTripType(), true);
        int defaultFlag = dto.getDefaultFlag() == null ? old.getDefaultFlag() : dto.getDefaultFlag();
        int disabledFlag = dto.getDisabledFlag() == null ? old.getDisabledFlag() : dto.getDisabledFlag();
        BusinessMaterialHelper.validateBinaryFlag(defaultFlag, "默认状态");
        BusinessMaterialHelper.validateBinaryFlag(disabledFlag, "禁用状态");

        if (countByCode(code, dto.getBusinessTypeId()) > 0) {
            throw new IllegalArgumentException("业务代码已存在：" + code);
        }
        if (countByName(name, dto.getBusinessTypeId()) > 0) {
            throw new IllegalArgumentException("业务类型名称已存在：" + name);
        }
        if (defaultFlag == 1) {
            resetOtherDefaultFlag(dto.getBusinessTypeId());
        }

        BusinessTypeDo entity = BeanUtil.copyProperties(dto, BusinessTypeDo.class);
        entity.setBusinessTypeName(name)
                .setBusinessTypeCode(code)
                .setDefaultFlag(defaultFlag)
                .setDisabledFlag(disabledFlag)
                .setEnterpriseId(old.getEnterpriseId())
                .setCreateUserId(old.getCreateUserId())
                .setCreateUserName(old.getCreateUserName())
                .setCreateTime(old.getCreateTime())
                .setUpdateTime(LocalDateTime.now());
        if (!updateById(entity)) {
            throw new IllegalStateException("修改业务类型失败：" + dto.getBusinessTypeId());
        }
        return dto.getBusinessTypeId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public List<Long> remove(List<Long> ids) {
        if (ids == null || ids.isEmpty()) {
            throw new IllegalArgumentException("请选择要删除的数据");
        }
        for (Long id : ids) {
            if (id == null || id <= 0) {
                throw new IllegalArgumentException("业务类型ID不合法");
            }
        }
        List<Long> uniqueIds = new ArrayList<>(new LinkedHashSet<>(ids));
        List<BusinessTypeDo> exists = listByIds(uniqueIds);
        List<Long> deletedIds = new ArrayList<>();
        for (BusinessTypeDo entity : exists) {
            deletedIds.add(entity.getBusinessTypeId());
        }
        if (deletedIds.isEmpty()) {
            return deletedIds;
        }
        long refCount = baseMapper.countOrderRefs(deletedIds);
        if (refCount > 0) {
            throw new IllegalStateException("有 " + refCount + " 个业务类型已被订单引用，不能删除");
        }
        removeByIds(deletedIds);
        return deletedIds;
    }

    private void validateTripType(Integer tripType, boolean required) {
        if (tripType == null) {
            if (required) {
                throw new IllegalArgumentException("运输类型不能为空");
            }
            return;
        }
        if (!SUPPORTED_TRIP_TYPES.contains(tripType)) {
            throw new IllegalArgumentException("运输类型仅支持1（去程）、2（回程）或3（短驳）");
        }
    }

    private void resetOtherDefaultFlag(Long excludeId) {
        lambdaUpdate()
                .eq(BusinessTypeDo::getDefaultFlag, 1)
                .ne(excludeId != null, BusinessTypeDo::getBusinessTypeId, excludeId)
                .set(BusinessTypeDo::getDefaultFlag, 0)
                .set(BusinessTypeDo::getUpdateTime, LocalDateTime.now())
                .update();
    }

    private long countByCode(String code, Long excludeId) {
        return lambdaQuery()
                .eq(BusinessTypeDo::getBusinessTypeCode, code)
                .ne(excludeId != null, BusinessTypeDo::getBusinessTypeId, excludeId)
                .count();
    }

    private long countByName(String name, Long excludeId) {
        return lambdaQuery()
                .eq(BusinessTypeDo::getBusinessTypeName, name)
                .ne(excludeId != null, BusinessTypeDo::getBusinessTypeId, excludeId)
                .count();
    }
}
