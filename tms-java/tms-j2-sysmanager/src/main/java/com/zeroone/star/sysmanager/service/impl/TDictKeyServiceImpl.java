package com.zeroone.star.sysmanager.service.impl;

import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.j2.sm.dd.DictTypeAddDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictTypeModifyDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.query.j2.sm.dd.DictTypeQuery;
import com.zeroone.star.project.vo.j2.sm.dd.DictTypePageVO;
import com.zeroone.star.project.vo.j2.sm.dd.DictTypeVO;
import com.zeroone.star.sysmanager.entity.TDictKey;
import com.zeroone.star.sysmanager.exception.DictTypeException;
import com.zeroone.star.sysmanager.mapper.TDictKeyMapper;
import com.zeroone.star.sysmanager.mapper.TDictValueMapper;
import com.zeroone.star.sysmanager.service.ITDictKeyService;
import lombok.RequiredArgsConstructor;
import org.springframework.dao.DuplicateKeyException;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.stream.Collectors;

/**
 * <p>
 * 字典-key表 服务实现类
 * </p>
 *
 * @author zlc
 * @since 2026-11-18
 */
@Service
@RequiredArgsConstructor
public class TDictKeyServiceImpl extends ServiceImpl<TDictKeyMapper, TDictKey> implements ITDictKeyService {

    private final TDictValueMapper dictValueMapper;

    private final MsTDictKeyMapper msTDictKeyMapper;

    @Override
    @Transactional(readOnly = true)
    public DictTypePageVO queryDictType(DictTypeQuery query) {
        if (query == null || query.getPageIndex() < 1 || query.getPageSize() < 1 || query.getPageSize() > 50) {
            throw invalid("页码必须大于0，每页条数必须在1至50之间");
        }
        String keyword = query.getKeyword() == null ? "" : query.getKeyword().trim();
        // 使用转义字符，使 % 和 _ 与原型中的“包含文本”语义一致。
        String pattern = keyword.isEmpty() ? null : "%" + keyword.replace("!", "!!")
                .replace("%", "!%").replace("_", "!_") + "%";
        // 分开统计搜索结果数量和全部未删除类型数量。
        long total = baseMapper.countDictTypes(pattern);
        long typeCount = pattern == null ? total : baseMapper.countDictTypes(null);
        // 越界页码修正到末页，空结果保留第1页。
        long pages = total == 0 ? 1 : 1 + (total - 1) / query.getPageSize();
        long pageIndex = Math.min(query.getPageIndex(), pages);

        DictTypePageVO result = new DictTypePageVO();
        result.setPageIndex(pageIndex);
        result.setPageSize(query.getPageSize());
        result.setTotal(total);
        result.setPages(pages);
        result.setTypeCount(typeCount);
        result.setRows(new ArrayList<>());
        if (total == 0) {
            return result;
        }

        // 总数已单独统计，分页查询不再执行 COUNT。
        Page<TDictKey> page = new Page<>(pageIndex, query.getPageSize(), false);
        List<TDictKey> records = baseMapper.selectDictTypePage(page, pattern).getRecords();
        if (records.isEmpty()) {
            return result;
        }
        // 批量统计当前页的字典项数量，避免逐条查询。
        List<Long> ids = records.stream().map(TDictKey::getDictKeyId).toList();
        // 按类型ID汇总数量，统一转换数据库返回的数值类型。
        Map<Long, Long> counts = dictValueMapper.countByDictKeyIds(ids).stream()
                .collect(Collectors.toMap(
                        row -> ((Number) row.get("dictKeyId")).longValue(),
                        row -> ((Number) row.get("itemCount")).longValue()));
        // 将数据库对象转换为分页行数据。
        result.setRows(records.stream().map(record -> {
            DictTypeVO vo = msTDictKeyMapper.tDictKeytoDictTypeVO(record);
            vo.setItemCount(counts.getOrDefault(record.getDictKeyId(), 0L));
            return vo;
        }).toList());
        return result;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addDictType(DictTypeAddDTO dto) {
        if (dto == null) {
            throw invalid("新增参数不能为空");
        }
        requiredText(dto.getKeyName(), "字典类型名称");
        String code = requiredText(dto.getKeyCode(), "字典类型编码");
        String remark = optionalRemark(dto.getRemark());
        // 仅校验未删除的编码，已删除编码允许复用。
        if (baseMapper.countActiveByCode(code) > 0) {
            throw failure("字典类型编码已存在，请更换");
        }
        TDictKey record = msTDictKeyMapper.dictTypeAddDTOtoTDictKey(dto);
        record.setRemark(remark);
        // 使用雪花ID，适配非自增主键。
        record.setDictKeyId(IdWorker.getId());
        record.setDeletedFlag((byte) 0);
        LocalDateTime now = LocalDateTime.now();
        record.setCreateTime(now);
        record.setUpdateTime(now);
        try {
            if (baseMapper.insertDictType(record) != 1) {
                throw failure("字典类型新增失败");
            }
        } catch (DuplicateKeyException e) {
            // 配套索引约束未删除编码唯一，处理并发请求绕过前置查重的情况。
            throw failure("字典类型编码已存在，请更换");
        }
        return record.getDictKeyId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Boolean modifyDictType(DictTypeModifyDTO dto) {
        if (dto == null) {
            throw invalid("修改参数不能为空");
        }
        requireId(dto.getDictKeyId());
        String name = requiredText(dto.getKeyName(), "字典类型名称");
        String remark = optionalRemark(dto.getRemark());
        TDictKey record = requireActiveType(dto.getDictKeyId());
        // 内容未变化时直接返回成功，避免重复更新。
        if (Objects.equals(record.getKeyName(), name) && Objects.equals(record.getRemark(), remark)) {
            return true;
        }
        record = msTDictKeyMapper.dictTypeModifyDTOtoTDictKey(dto);
        record.setRemark(remark);
        if (baseMapper.updateDictType(record) != 1) {
            throw failure("字典类型修改失败");
        }
        return true;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Boolean removeDictType(Long dictKeyId) {
        requireId(dictKeyId);
        requireActiveType(dictKeyId);
        if (baseMapper.removeDictType(dictKeyId) != 1) {
            throw failure("字典类型删除失败");
        }
        // 零个字典项也允许删除；子项更新失败时异常向外抛出，父表更新一并回滚。
        dictValueMapper.removeByDictKeyId(dictKeyId);
        return true;
    }

    /** 锁定未删除的类型，供修改和删除使用。 */
    private TDictKey requireActiveType(Long dictKeyId) {
        TDictKey record = baseMapper.selectDictTypeForUpdate(dictKeyId);
        if (record == null) {
            throw failure("字典类型不存在或已删除");
        }
        return record;
    }

    private static void requireId(Long id) {
        if (id == null || id <= 0) {
            throw invalid("字典类型ID必须大于0");
        }
    }

    /** 去除首尾空格，并校验必填文本及长度。 */
    private static String requiredText(String value, String field) {
        String text = value == null ? "" : value.trim();
        if (text.isBlank()) {
            throw invalid(field + "不能为空");
        }
        if (text.length() > 50) {
            throw invalid(field + "不能超过50个字符");
        }
        return text;
    }

    /** 校验备注长度，空白备注按清空处理。 */
    private static String optionalRemark(String value) {
        String text = value == null ? "" : value.trim();
        if (text.length() > 500) {
            throw invalid("备注不能超过500个字符");
        }
        return text.isEmpty() ? null : text;
    }

    private static DictTypeException invalid(String message) {
        return new DictTypeException(ResultStatus.PARAMS_INVALID, message);
    }

    private static DictTypeException failure(String message) {
        return new DictTypeException(ResultStatus.FAIL, message);
    }
}
