package com.zeroone.star.sysmanager.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictValueDTO;
import com.zeroone.star.project.query.j2.sm.dd.DictValueNameQuery;
import com.zeroone.star.project.query.j2.sm.dd.DictValueQuery;
import com.zeroone.star.project.vo.j2.sm.dd.DictValueNameVO;
import com.zeroone.star.project.vo.j2.sm.dd.DictValueVO;
import com.zeroone.star.sysmanager.entity.TDictValue;
import com.baomidou.mybatisplus.extension.service.IService;

import java.util.List;

/**
 * <p>
 * 字典-value表 服务类
 * </p>
 *
 * @author blue
 * @since 2026-11-18
 */
public interface ITDictValueService extends IService<TDictValue> {

    boolean modifyDictValue(DictValueDTO dictValueDTO);

    PageDTO<DictValueVO> queryDictValueList(DictValueQuery dictValueQuery);

    List<DictValueNameVO> queryDictValueNameList(DictValueNameQuery dictValueNameQuery);

    boolean deleteDictValue(Long dictKeyId, Long dictValueId);

    boolean add(TDictValue tDictValue);
}
