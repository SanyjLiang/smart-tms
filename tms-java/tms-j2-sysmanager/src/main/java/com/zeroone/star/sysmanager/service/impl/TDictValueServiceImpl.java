package com.zeroone.star.sysmanager.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.UpdateWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictValueDTO;
import com.zeroone.star.project.query.j2.sm.dd.DictValueNameQuery;
import com.zeroone.star.project.query.j2.sm.dd.DictValueQuery;
import com.zeroone.star.project.vo.j2.sm.dd.DictValueNameVO;
import com.zeroone.star.project.vo.j2.sm.dd.DictValueVO;
import com.zeroone.star.sysmanager.entity.TDictKey;
import com.zeroone.star.sysmanager.entity.TDictValue;
import com.zeroone.star.sysmanager.mapper.TDictKeyMapper;
import com.zeroone.star.sysmanager.mapper.TDictValueMapper;
import com.zeroone.star.sysmanager.service.ITDictValueService;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import jakarta.annotation.Resource;
import lombok.SneakyThrows;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.util.List;
import java.util.stream.Collectors;

/**
 * <p>
 * 字典-value表 服务实现类
 * </p>
 *
 * @author blue
 * @since 2026-11-18
 */
@Service
public class TDictValueServiceImpl extends ServiceImpl<TDictValueMapper, TDictValue> implements ITDictValueService {

    @Resource
    public MsTDictValueMapper msTDictValueMapper;

    @Resource
    public TDictKeyMapper tDictKeyMapper;

    @SneakyThrows
    @Override
    public boolean modifyDictValue(DictValueDTO dictValueDTO) {
        Long dictValueId = dictValueDTO.getDictValueId();
        Long dictKeyId = dictValueDTO.getDictKeyId();
        requireId(dictValueId, "字典项ID");
        requireActiveDictKey(dictKeyId);

        TDictValue tDictValue = msTDictValueMapper.dictValueDTOtoTDictValue(dictValueDTO);

        // 编码查重需排除自身，已删除项允许复用编码，与新增语义一致。
        TDictValue existValue = baseMapper.selectOne(new QueryWrapper<TDictValue>()
                .eq("deleted_flag", 0)
                .eq("dict_key_id", dictKeyId)
                .eq("value_code", tDictValue.getValueCode())
                .ne("dict_value_id", dictValueId));
        if (existValue != null) {
            throw new Exception("字典项编码重复");
        }

        UpdateWrapper<TDictValue> wrapper = new UpdateWrapper<TDictValue>()
                .eq("dict_key_id", tDictValue.getDictKeyId())
                .eq("dict_value_id", tDictValue.getDictValueId())
                .eq("deleted_flag", 0);

        return update(tDictValue, wrapper);
    }

    @Override
    public PageDTO<DictValueVO> queryDictValueList(DictValueQuery dictValueQuery) {
        requireActiveDictKey(dictValueQuery.getDictKeyId());

        Page<TDictValue> page = new Page<>(dictValueQuery.getPageIndex(), dictValueQuery.getPageSize());

        QueryWrapper<TDictValue> wrapper = new QueryWrapper<TDictValue>()
                .eq("dict_key_id", dictValueQuery.getDictKeyId())
                .eq("deleted_flag", 0)
                .orderByAsc("sort");

        Page<TDictValue> resultPage = baseMapper.selectPage(page, wrapper);

        return PageDTO.create(resultPage, src -> msTDictValueMapper.tDictValuetoDictValueVO(src));
    }

    @SneakyThrows
    @Override
    public List<DictValueNameVO> queryDictValueNameList(DictValueNameQuery dictValueNameQuery) {
        String keyCode = dictValueNameQuery.getKeyCode();

        if(!StringUtils.hasText(keyCode)) {
            throw new Exception("字典编码不能为空");
        }

        TDictKey dictKey = tDictKeyMapper.selectOne(new QueryWrapper<TDictKey>()
                .eq("key_code", keyCode)
                .eq("deleted_flag", 0));
        if (dictKey == null) {
            throw new Exception("字典编码不存在");
        }

        QueryWrapper<TDictValue> wrapper = new QueryWrapper<TDictValue>()
                .eq("dict_key_id", dictKey.getDictKeyId())
                .eq("deleted_flag", 0).orderByAsc("sort");

        List<TDictValue> result = baseMapper.selectList(wrapper);

        if(result == null || result.isEmpty())
            return List.of();

        return result.stream()
                .map(tDV -> msTDictValueMapper.tDictValuetoDictValueNameVO(tDV))
                .collect(Collectors.toList());
    }

    @Override
    public boolean deleteDictValue(Long dictKeyId, Long dictValueId) {
        requireId(dictValueId, "字典项ID");
        requireActiveDictKey(dictKeyId);

        UpdateWrapper<TDictValue> wrapper = new UpdateWrapper<TDictValue>()
                .set("deleted_flag", 1)
                .eq("dict_key_id", dictKeyId)
                .eq("dict_value_id", dictValueId)
                .eq("deleted_flag", 0);

        return update(wrapper);
    }

    @SneakyThrows
    @Override
    public boolean add(TDictValue tDictValue) {
        requireActiveDictKey(tDictValue.getDictKeyId());

        TDictValue existValue = baseMapper.selectOne(new QueryWrapper<TDictValue>()
                .eq("deleted_flag", 0)
                .eq("dict_key_id", tDictValue.getDictKeyId())
                .eq("value_code", tDictValue.getValueCode()));

        if(existValue != null) {
            throw new Exception("字典值已存在，不允许重复添加");
        }

        return save(tDictValue);
    }

    /** 校验字典项ID合法，为null或小于等于0时抛出参数异常。 */
    @SneakyThrows
    private static void requireId(Long id, String field) {
        if (id == null || id <= 0) {
            throw new Exception(field + "必须大于0");
        }
    }

    /** 校验所属字典类型有效：ID必须大于0且记录未删除。 */
    @SneakyThrows
    private void requireActiveDictKey(Long dictKeyId) {
        requireId(dictKeyId, "所属字典类型ID");
        TDictKey dictKey = tDictKeyMapper.selectOne(new QueryWrapper<TDictKey>()
                .eq("dict_key_id", dictKeyId)
                .eq("deleted_flag", 0));
        if (dictKey == null) {
            throw new Exception("所属字典类型不存在或已删除");
        }
    }
}
