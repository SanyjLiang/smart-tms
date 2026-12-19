package com.zeroone.star.sysmanager.service;

import com.zeroone.star.sysmanager.entity.TDictKey;
import com.zeroone.star.project.dto.j2.sm.dd.DictTypeAddDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictTypeModifyDTO;
import com.zeroone.star.project.query.j2.sm.dd.DictTypeQuery;
import com.zeroone.star.project.vo.j2.sm.dd.DictTypePageVO;
import com.baomidou.mybatisplus.extension.service.IService;

/**
 * <p>
 * 字典-key表 服务类
 * </p>
 *
 * @author zlc
 * @since 2026-11-18
 */
public interface ITDictKeyService extends IService<TDictKey> {

    /** 分页查询字典类型，并统计字典项数量。 */
    DictTypePageVO queryDictType(DictTypeQuery query);

    /** 新增字典类型，返回生成的主键。 */
    Long addDictType(DictTypeAddDTO dto);

    /** 修改名称和备注，类型编码保持不变。 */
    Boolean modifyDictType(DictTypeModifyDTO dto);

    /** 在同一事务中逻辑删除类型及其字典项。 */
    Boolean removeDictType(Long dictKeyId);
}

