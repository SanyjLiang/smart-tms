package com.zeroone.star.sysmanager.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import org.apache.ibatis.annotations.Param;
import com.zeroone.star.sysmanager.entity.TDictKey;

/**
 * <p>
 * 字典-key表 Mapper 接口
 * </p>
 *
 * @author zlc
 * @since 2026-11-24
 */
public interface TDictKeyMapper extends BaseMapper<TDictKey> {

    /** 统计匹配的未删除类型，keywordPattern 为 null 时统计全部。 */
    long countDictTypes(@Param("keywordPattern") String keywordPattern);

    /** 按创建时间和主键排序，查询当前页类型。 */
    IPage<TDictKey> selectDictTypePage(IPage<TDictKey> page,
                                     @Param("keywordPattern") String keywordPattern);

    /** 忽略大小写检查编码是否已被未删除类型使用。 */
    long countActiveByCode(@Param("keyCode") String keyCode);

    /** 查询并锁定未删除的类型，配合业务事务使用。 */
    TDictKey selectDictTypeForUpdate(@Param("dictKeyId") Long dictKeyId);

    /** 保存类型，主键和时间由业务层填充。 */
    int insertDictType(TDictKey dictKey);

    /** 仅更新名称、备注和更新时间，备注支持清空。 */
    int updateDictType(TDictKey dictKey);

    /** 将类型标记为已删除，保留历史记录。 */
    int removeDictType(@Param("dictKeyId") Long dictKeyId);
}

