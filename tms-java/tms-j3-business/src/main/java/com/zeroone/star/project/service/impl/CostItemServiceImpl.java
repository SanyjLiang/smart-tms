package com.zeroone.star.project.service.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemAddDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemDTO;
import com.zeroone.star.project.entity.CostItemDO;
import com.zeroone.star.project.exception.CostItemBusinessException;
import com.zeroone.star.project.mapper.CostItemMapper;
import com.zeroone.star.project.query.j3.costitem.CostItemQuery;
import com.zeroone.star.project.service.ICostItemService;
import com.zeroone.star.project.vo.j3.costitem.CostItemVO;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.List;
import java.util.Set;

/**
 * <p>
 * 费用项目业务服务实现。
 * </p>
 *
 * @author Sherry
 * @since 2026-11-24
 */
@Service
public class CostItemServiceImpl
        extends ServiceImpl<CostItemMapper, CostItemDO>
        implements ICostItemService {

    private static final Set<Integer> SUPPORTED_TYPES = Set.of(1, 50);
    private static final Set<Integer> SUPPORTED_CATEGORIES = Set.of(1, 10, 15, 100);
    private static final long MAX_PAGE_SIZE = 100L;
    private static final int MAX_NAME_LENGTH = 100;
    private static final int MAX_REMARK_LENGTH = 1000;
    private static final int MAX_BATCH_SIZE = 100;
    private static final int MAX_CREATE_USER_NAME_LENGTH = 50;

    private final UserHolder userHolder;

    public CostItemServiceImpl(UserHolder userHolder) {
        this.userHolder = userHolder;
    }

    @Override
    @Transactional(readOnly = true)
    public PageDTO<CostItemVO> queryCostItemList(CostItemQuery query) {
        if (query == null) {
            throw new CostItemBusinessException("查询条件不能为空");
        }
        if (query.getPageIndex() < 1) {
            throw new CostItemBusinessException("页码最小值为1");
        }

        long pageSize = Math.min(Math.max(query.getPageSize(), 1L), MAX_PAGE_SIZE);
        CostItemQuery normalizedQuery = normalizeQuery(query);
        Page<CostItemDO> page = baseMapper.selectCostItemPage(
                new Page<>(query.getPageIndex(), pageSize), normalizedQuery);
        List<CostItemVO> rows = page.getRecords().stream()
                .map(this::toCostItemVO)
                .toList();
        return new PageDTO<>(
                page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), rows);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addCostItem(CostItemAddDTO dto) {
        if (dto == null) {
            throw new CostItemBusinessException("新增数据不能为空");
        }
        String name = normalizeRequiredName(dto.getName());
        int type = validateType(dto.getType());
        int category = validateCategory(dto.getCategory());
        validateSeq(dto.getSeq());
        String remark = normalizeRemark(dto.getRemark());

        UserDTO currentUser = getCurrentUser();
        Long createUserId = parseUserId(currentUser.getId());
        String createUserName = normalizeCreateUserName(currentUser.getUsername());
        if (baseMapper.countDuplicate(name, type, category, null) > 0) {
            throw new CostItemBusinessException("同一类型和分类下费用项目名称已存在");
        }

        LocalDateTime now = LocalDateTime.now();
        CostItemDO entity = new CostItemDO()
                .setName(name)
                .setSeq(dto.getSeq())
                .setType(type)
                .setCategory(category)
                .setRemark(remark)
                .setDeletedFlag(0)
                .setCreateTime(now)
                .setUpdateTime(now)
                .setCreateUserId(createUserId)
                .setCreateUserName(createUserName);
        if (baseMapper.insert(entity) != 1 || entity.getCostItemId() == null) {
            throw new CostItemBusinessException("新增费用项目失败");
        }
        return entity.getCostItemId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long modifyCostItem(CostItemDTO dto) {
        if (dto == null || dto.getCostItemId() == null) {
            throw new CostItemBusinessException("费用项目编号不能为空");
        }
        String name = normalizeRequiredName(dto.getName());
        int type = validateType(dto.getType());
        int category = validateCategory(dto.getCategory());
        validateSeq(dto.getSeq());
        String remark = normalizeRemark(dto.getRemark());

        CostItemDO existing = baseMapper.selectActiveByIdForUpdate(dto.getCostItemId());
        if (existing == null || !Integer.valueOf(0).equals(existing.getDeletedFlag())) {
            throw new CostItemBusinessException("费用项目不存在或已被删除");
        }
        if (baseMapper.countDuplicate(name, type, category, dto.getCostItemId()) > 0) {
            throw new CostItemBusinessException("同一类型和分类下费用项目名称已存在");
        }

        CostItemDO entity = new CostItemDO()
                .setCostItemId(dto.getCostItemId())
                .setName(name)
                .setSeq(dto.getSeq())
                .setType(type)
                .setCategory(category)
                .setRemark(remark)
                .setUpdateTime(LocalDateTime.now());
        if (baseMapper.updateCostItem(entity) != 1) {
            throw new CostItemBusinessException("费用项目不存在或修改失败");
        }
        return dto.getCostItemId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public List<Long> removeCostItem(List<Long> ids) {
        if (ids == null || ids.isEmpty()) {
            throw new CostItemBusinessException("请选择要删除的费用项目");
        }
        if (ids.size() > MAX_BATCH_SIZE) {
            throw new CostItemBusinessException("单次最多删除100个费用项目");
        }
        if (ids.stream().anyMatch(id -> id == null || id <= 0)) {
            throw new CostItemBusinessException("费用项目编号必须大于0");
        }

        List<Long> distinctIds = ids.stream().distinct().sorted().toList();
        List<Long> existingIds = baseMapper.selectExistingIds(distinctIds);
        if (existingIds == null || existingIds.isEmpty()) {
            return List.of();
        }
        int affectedRows = baseMapper.logicalDeleteByIds(existingIds, LocalDateTime.now());
        if (affectedRows != existingIds.size()) {
            throw new CostItemBusinessException("费用项目删除失败，请刷新后重试");
        }
        return existingIds;
    }

    private CostItemQuery normalizeQuery(CostItemQuery query) {
        CostItemQuery normalized = new CostItemQuery();
        normalized.setPageIndex(query.getPageIndex());
        normalized.setPageSize(Math.min(query.getPageSize(), MAX_PAGE_SIZE));
        String name = normalizeQueryName(query.getName());
        normalized.setName(name);
        normalized.setType(query.getType() == null ? null : validateType(query.getType()));
        normalized.setCategory(
                query.getCategory() == null ? null : validateCategory(query.getCategory()));
        return normalized;
    }

    private CostItemVO toCostItemVO(CostItemDO entity) {
        CostItemVO vo = new CostItemVO();
        vo.setCostItemId(entity.getCostItemId());
        vo.setName(entity.getName());
        vo.setSeq(entity.getSeq());
        vo.setType(entity.getType());
        vo.setCategory(entity.getCategory());
        vo.setRemark(entity.getRemark());
        vo.setCreateUserName(entity.getCreateUserName());
        vo.setCreateTime(entity.getCreateTime());
        return vo;
    }

    private UserDTO getCurrentUser() {
        UserDTO currentUser = userHolder.getCurrentUser();
        if (currentUser == null
                || !StringUtils.hasText(currentUser.getId())
                || !StringUtils.hasText(currentUser.getUsername())) {
            throw new CostItemBusinessException("当前用户未登录或登录信息不完整");
        }
        return currentUser;
    }

    private Long parseUserId(String userId) {
        try {
            return Long.valueOf(userId);
        } catch (NumberFormatException exception) {
            throw new CostItemBusinessException("当前用户编号格式错误");
        }
    }

    private String normalizeRequiredName(String name) {
        String normalized = trimToNull(name);
        if (normalized == null) {
            throw new CostItemBusinessException("费用项目名称不能为空");
        }
        if (normalized.length() > MAX_NAME_LENGTH) {
            throw new CostItemBusinessException("费用项目名称不能超过100个字符");
        }
        return normalized;
    }

    private String normalizeQueryName(String name) {
        String normalized = trimToNull(name);
        if (normalized != null && normalized.length() > MAX_NAME_LENGTH) {
            throw new CostItemBusinessException("费用项目名称不能超过100个字符");
        }
        if (normalized == null) {
            return null;
        }
        return normalized
                .replace("!", "!!")
                .replace("%", "!%")
                .replace("_", "!_");
    }

    private String normalizeCreateUserName(String userName) {
        String normalized = trimToNull(userName);
        if (normalized == null) {
            throw new CostItemBusinessException("当前用户信息不完整");
        }
        if (normalized.length() > MAX_CREATE_USER_NAME_LENGTH) {
            throw new CostItemBusinessException("当前用户名称不能超过50个字符");
        }
        return normalized;
    }

    private void validateSeq(Integer seq) {
        if (seq == null) {
            throw new CostItemBusinessException("排序不能为空");
        }
        if (seq < 0) {
            throw new CostItemBusinessException("排序不能小于0");
        }
    }

    private int validateType(Integer type) {
        if (type == null) {
            throw new CostItemBusinessException("费用类型不能为空");
        }
        if (!SUPPORTED_TYPES.contains(type)) {
            throw new CostItemBusinessException("费用类型仅支持1或50");
        }
        return type;
    }

    private int validateCategory(Integer category) {
        if (category == null) {
            throw new CostItemBusinessException("费用分类不能为空");
        }
        if (!SUPPORTED_CATEGORIES.contains(category)) {
            throw new CostItemBusinessException("费用分类仅支持1、10、15或100");
        }
        return category;
    }

    private String normalizeRemark(String remark) {
        String normalized = trimToNull(remark);
        if (normalized != null && normalized.length() > MAX_REMARK_LENGTH) {
            throw new CostItemBusinessException("费用项目备注不能超过1000个字符");
        }
        return normalized;
    }

    private String trimToNull(String value) {
        if (value == null) {
            return null;
        }
        String trimmed = value.strip();
        return trimmed.isEmpty() ? null : trimmed;
    }
}
