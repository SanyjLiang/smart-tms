package com.zeroone.star.project.service.impl;

import cn.hutool.core.bean.BeanUtil;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.contracttemplate.ContractTemplateAddDTO;
import com.zeroone.star.project.dto.j3.contracttemplate.ContractTemplateDTO;
import com.zeroone.star.project.entity.ContractTemplateDO;
import com.zeroone.star.project.mapper.ContractTemplateMapper;
import com.zeroone.star.project.query.j3.contracttemplate.ContractTemplateQuery;
import com.zeroone.star.project.service.IContractTemplateService;
import com.zeroone.star.project.util.BusinessMaterialHelper;
import com.zeroone.star.project.vo.j3.contracttemplate.ContractTemplateNameVO;
import com.zeroone.star.project.vo.j3.contracttemplate.ContractTemplateVO;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;

/**
 * <p>
 * 合同模板 服务实现类
 * </p>
 *
 * @author 奈奈
 * @since 2026-11-21
 */
@Service
public class ContractTemplateServiceImpl extends ServiceImpl<ContractTemplateMapper, ContractTemplateDO> implements IContractTemplateService {

    @Override
    public List<ContractTemplateNameVO> listTemplateNames() {
        return lambdaQuery()
                .select(ContractTemplateDO::getTemplateId, ContractTemplateDO::getTemplateName)
                .eq(ContractTemplateDO::getDisableFlag, 0)
                .orderByAsc(ContractTemplateDO::getTemplateId)
                .list()
                .stream()
                .map(template -> {
                    ContractTemplateNameVO vo = new ContractTemplateNameVO();
                    vo.setTemplateId(template.getTemplateId());
                    vo.setTemplateName(template.getTemplateName());
                    return vo;
                })
                .toList();
    }

    @Override
    public PageDTO<ContractTemplateVO> pageTemplates(ContractTemplateQuery query) {
        BusinessMaterialHelper.validateDateRange(query.getCreateTimeBegin(), query.getCreateTimeEnd());
        BusinessMaterialHelper.validateBinaryFlag(query.getDisableFlag(), "禁用状态");

        LambdaQueryWrapper<ContractTemplateDO> conditions = Wrappers.lambdaQuery(ContractTemplateDO.class)
                .select(ContractTemplateDO::getTemplateId, ContractTemplateDO::getTemplateName,
                        ContractTemplateDO::getTemplateContent, ContractTemplateDO::getDisableFlag,
                        ContractTemplateDO::getCreateTime);

        String keyword = query.getKeyword() == null ? "" : query.getKeyword().strip();
        if (!keyword.isEmpty()) {
            Long keywordId = BusinessMaterialHelper.tryParsePositiveLong(keyword);
            conditions.and(match -> match.like(ContractTemplateDO::getTemplateName, keyword)
                    .or(keywordId != null, m -> m.eq(ContractTemplateDO::getTemplateId, keywordId)));
        }
        conditions.eq(query.getDisableFlag() != null, ContractTemplateDO::getDisableFlag, query.getDisableFlag());
        if (query.getCreateTimeBegin() != null) {
            conditions.ge(ContractTemplateDO::getCreateTime, query.getCreateTimeBegin().atStartOfDay());
        }
        if (query.getCreateTimeEnd() != null) {
            conditions.lt(ContractTemplateDO::getCreateTime, query.getCreateTimeEnd().plusDays(1).atStartOfDay());
        }
        conditions.orderByDesc(ContractTemplateDO::getCreateTime, ContractTemplateDO::getTemplateId);

        Page<ContractTemplateDO> page = baseMapper.selectPage(new Page<>(query.getPageIndex(), query.getPageSize()), conditions);
        List<ContractTemplateVO> rows = page.getRecords().stream()
                .map(template -> BeanUtil.copyProperties(template, ContractTemplateVO.class))
                .toList();
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), rows);
    }

    @Override
    public ContractTemplateDTO getTemplateDetail(Long id) {
        if (id == null || id <= 0) {
            throw new IllegalArgumentException("合同模板编号不合法");
        }
        ContractTemplateDO entity = getById(id);
        if (entity == null) {
            return null;
        }
        return BeanUtil.copyProperties(entity, ContractTemplateDTO.class);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addTemplate(ContractTemplateAddDTO dto) {
        String name = dto.getTemplateName().trim();
        int disableFlag = dto.getDisableFlag() == null ? 0 : dto.getDisableFlag();
        BusinessMaterialHelper.validateBinaryFlag(disableFlag, "禁用状态");

        if (countByName(name, null) > 0) {
            throw new IllegalArgumentException("合同模板名称已存在：" + name);
        }

        LocalDateTime now = LocalDateTime.now();
        ContractTemplateDO entity = new ContractTemplateDO()
                .setTemplateName(name)
                .setTemplateContent(dto.getTemplateContent())
                .setDisableFlag(disableFlag)
                .setCreateTime(now)
                .setUpdateTime(now);
        if (!save(entity)) {
            return null;
        }
        return entity.getTemplateId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public boolean modifyTemplate(ContractTemplateDTO dto) {
        ContractTemplateDO old = getById(dto.getTemplateId());
        if (old == null) {
            throw new IllegalArgumentException("合同模板不存在：" + dto.getTemplateId());
        }
        String name = dto.getTemplateName().trim();
        int disableFlag = dto.getDisableFlag() == null ? old.getDisableFlag() : dto.getDisableFlag();
        BusinessMaterialHelper.validateBinaryFlag(disableFlag, "禁用状态");

        if (countByName(name, dto.getTemplateId()) > 0) {
            throw new IllegalArgumentException("合同模板名称已存在：" + name);
        }

        return lambdaUpdate()
                .eq(ContractTemplateDO::getTemplateId, dto.getTemplateId())
                .set(ContractTemplateDO::getTemplateName, name)
                .set(ContractTemplateDO::getTemplateContent, dto.getTemplateContent())
                .set(ContractTemplateDO::getDisableFlag, disableFlag)
                .set(ContractTemplateDO::getUpdateTime, LocalDateTime.now())
                .update();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public List<Long> removeTemplates(List<Long> ids) {
        if (ids == null || ids.isEmpty()) {
            throw new IllegalArgumentException("请选择要删除的合同模板");
        }
        for (Long id : ids) {
            if (id == null || id <= 0) {
                throw new IllegalArgumentException("合同模板ID不合法");
            }
        }
        List<Long> uniqueIds = new ArrayList<>(new LinkedHashSet<>(ids));
        List<Long> existIds = listByIds(uniqueIds).stream()
                .map(ContractTemplateDO::getTemplateId)
                .toList();
        if (existIds.size() != uniqueIds.size()) {
            throw new IllegalStateException("部分合同模板不存在，批量删除失败");
        }
        if (baseMapper.countContractTypeRefs(existIds) > 0) {
            throw new IllegalStateException("合同模板已被合同类型引用，不能删除");
        }
        if (baseMapper.countContractRefs(existIds) > 0) {
            throw new IllegalStateException("合同模板已被合同引用，不能删除");
        }
        if (!removeByIds(existIds)) {
            throw new IllegalStateException("删除合同模板失败");
        }
        return existIds;
    }

    private long countByName(String templateName, Long excludeId) {
        return lambdaQuery()
                .eq(ContractTemplateDO::getTemplateName, templateName)
                .ne(excludeId != null, ContractTemplateDO::getTemplateId, excludeId)
                .count();
    }
}
