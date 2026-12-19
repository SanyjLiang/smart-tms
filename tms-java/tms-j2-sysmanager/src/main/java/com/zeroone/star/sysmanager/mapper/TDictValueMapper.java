package com.zeroone.star.sysmanager.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.sysmanager.entity.TDictValue;
import org.apache.ibatis.annotations.Param;

import java.util.List;
import java.util.Map;

/**
 * <p>
 * 描述：字典项批量统计及关联逻辑删除数据访问接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 世界
 * @version 1.0.0
 */
public interface TDictValueMapper extends BaseMapper<TDictValue> {

    /** 批量统计未删除字典项数量，返回包含 dictKeyId、itemCount 的 Map 行。 */
    List<Map<String, Object>> countByDictKeyIds(@Param("dictKeyIds") List<Long> dictKeyIds);

    /** 逻辑删除指定类型下的未删除字典项。 */
    int removeByDictKeyId(@Param("dictKeyId") Long dictKeyId);
}
