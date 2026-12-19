package com.zeroone.star.project.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.company.CompanyAddDTO;
import com.zeroone.star.project.dto.j3.company.CompanyDTO;
import com.zeroone.star.project.entity.CompanyDO;
import com.zeroone.star.project.mapper.CompanyMapper;
import com.zeroone.star.project.query.j3.company.CompanyQuery;
import com.zeroone.star.project.service.ICompanyService;
import com.zeroone.star.project.util.BusinessMaterialHelper;
import com.zeroone.star.project.vo.j3.company.CompanyVO;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;

/**
 * <p>
 * 描述：船公司 服务实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author 离
 * @since 2026-11-23
 */
@Service
public class CompanyServiceImpl extends ServiceImpl<CompanyMapper, CompanyDO> implements ICompanyService {

    @Autowired(required = false)
    private UserHolder userHolder;

    @Override
    public PageDTO<CompanyVO> listCompany(CompanyQuery query) {
        BusinessMaterialHelper.validateDateRange(query.getCreateTimeBegin(), query.getCreateTimeEnd());
        BusinessMaterialHelper.validateBinaryFlag(query.getDisabledFlag(), "禁用状态");

        LocalDateTime begin = query.getCreateTimeBegin() == null
                ? null : query.getCreateTimeBegin().atStartOfDay();
        LocalDateTime end = query.getCreateTimeEnd() == null
                ? null : query.getCreateTimeEnd().plusDays(1).atStartOfDay();
        String keyword = query.getKeyword() == null ? null : query.getKeyword().trim();

        LambdaQueryWrapper<CompanyDO> wrapper = Wrappers.lambdaQuery(CompanyDO.class)
                .select(CompanyDO::getCompanyId,
                        CompanyDO::getCompanyName,
                        CompanyDO::getCompanyCode,
                        CompanyDO::getContact,
                        CompanyDO::getContactPhone,
                        CompanyDO::getRemark,
                        CompanyDO::getDisabledFlag,
                        CompanyDO::getCreateUserName,
                        CompanyDO::getCreateTime)
                .and(StringUtils.hasText(keyword), w -> w
                        .like(CompanyDO::getCompanyName, keyword).or()
                        .like(CompanyDO::getCompanyCode, keyword).or()
                        .like(CompanyDO::getContact, keyword).or()
                        .like(CompanyDO::getContactPhone, keyword).or()
                        .like(CompanyDO::getCreateUserName, keyword))
                .ge(begin != null, CompanyDO::getCreateTime, begin)
                .lt(end != null, CompanyDO::getCreateTime, end)
                .eq(query.getDisabledFlag() != null, CompanyDO::getDisabledFlag, query.getDisabledFlag())
                .orderByDesc(CompanyDO::getCreateTime);

        Page<CompanyDO> page = page(new Page<>(query.getPageIndex(), query.getPageSize()), wrapper);
        return BusinessMaterialHelper.ensureRowsNotNull(PageDTO.create(page, CompanyVO::new));
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addCompany(CompanyAddDTO dto) {
        String name = dto.getCompanyName().trim();
        String code = dto.getCompanyCode().trim();
        int disabledFlag = dto.getDisabledFlag() == null ? 0 : dto.getDisabledFlag();
        BusinessMaterialHelper.validateBinaryFlag(disabledFlag, "禁用状态");

        if (count(Wrappers.lambdaQuery(CompanyDO.class).eq(CompanyDO::getCompanyCode, code)) > 0) {
            throw new IllegalArgumentException("公司编号已存在：" + code);
        }
        if (count(Wrappers.lambdaQuery(CompanyDO.class).eq(CompanyDO::getCompanyName, name)) > 0) {
            throw new IllegalArgumentException("公司名称已存在：" + name);
        }

        UserDTO user = BusinessMaterialHelper.getCurrentUserSafely(userHolder);
        LocalDateTime now = LocalDateTime.now();

        CompanyDO entity = new CompanyDO()
                .setCompanyName(name)
                .setCompanyCode(code)
                .setContact(dto.getContact())
                .setContactPhone(dto.getContactPhone())
                .setRemark(dto.getRemark())
                .setDisabledFlag(disabledFlag)
                .setDeletedFlag(0)
                .setCreateUserId(BusinessMaterialHelper.resolveUserId(user))
                .setCreateUserName(BusinessMaterialHelper.resolveUserName(user))
                .setCreateTime(now)
                .setUpdateTime(now);

        if (!save(entity)) {
            throw new IllegalStateException("新增船公司失败");
        }
        return entity.getCompanyId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long modifyCompany(CompanyDTO dto) {
        CompanyDO old = getById(dto.getCompanyId());
        if (old == null) {
            throw new IllegalArgumentException("船公司不存在或已删除：" + dto.getCompanyId());
        }

        String name = dto.getCompanyName().trim();
        String code = dto.getCompanyCode().trim();
        int disabledFlag = dto.getDisabledFlag() == null ? old.getDisabledFlag() : dto.getDisabledFlag();
        BusinessMaterialHelper.validateBinaryFlag(disabledFlag, "禁用状态");

        long codeDuplicate = count(Wrappers.lambdaQuery(CompanyDO.class)
                .eq(CompanyDO::getCompanyCode, code)
                .ne(CompanyDO::getCompanyId, dto.getCompanyId()));
        if (codeDuplicate > 0) {
            throw new IllegalArgumentException("公司编号已被其他记录使用：" + code);
        }

        long nameDuplicate = count(Wrappers.lambdaQuery(CompanyDO.class)
                .eq(CompanyDO::getCompanyName, name)
                .ne(CompanyDO::getCompanyId, dto.getCompanyId()));
        if (nameDuplicate > 0) {
            throw new IllegalArgumentException("公司名称已被其他记录使用：" + name);
        }

        boolean updated = lambdaUpdate()
                .eq(CompanyDO::getCompanyId, dto.getCompanyId())
                .set(CompanyDO::getCompanyName, name)
                .set(CompanyDO::getCompanyCode, code)
                .set(CompanyDO::getContact, dto.getContact())
                .set(CompanyDO::getContactPhone, dto.getContactPhone())
                .set(CompanyDO::getRemark, dto.getRemark())
                .set(CompanyDO::getDisabledFlag, disabledFlag)
                .set(CompanyDO::getUpdateTime, LocalDateTime.now())
                .update();
        if (!updated) {
            throw new IllegalStateException("修改船公司失败：" + dto.getCompanyId());
        }
        return dto.getCompanyId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public List<Long> removeCompany(List<Long> ids) {
        if (ids == null || ids.isEmpty()) {
            throw new IllegalArgumentException("请选择要删除的船公司");
        }
        for (Long id : ids) {
            if (id == null || id <= 0) {
                throw new IllegalArgumentException("船公司ID不合法");
            }
        }
        List<Long> uniqueIds = new ArrayList<>(new LinkedHashSet<>(ids));
        List<Long> existIds = listByIds(uniqueIds).stream()
                .map(CompanyDO::getCompanyId)
                .toList();
        if (existIds.size() != uniqueIds.size()) {
            throw new IllegalStateException("部分船公司不存在或已被删除，批量删除失败");
        }
        if (!removeByIds(existIds)) {
            throw new IllegalStateException("删除船公司失败");
        }
        return existIds;
    }
}
