package com.zeroone.star.project.j2.sm.dd;

import com.zeroone.star.project.dto.j2.sm.dd.DictTypeAddDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictTypeModifyDTO;
import com.zeroone.star.project.query.j2.sm.dd.DictTypeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.dd.DictTypePageVO;

/**
 * <p>
 * 描述：数据字典类型接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 世界
 * @version 1.0.0
 */
public interface DictTypeApis {

    /**
     * 按名称或编码关键字查询未删除类型，返回分页数据及未删除字典项数量。
     *
     * @param query 条件和分页参数
     * @return 匹配的分页列表及全部未删除类型数
     */
    JsonVO<DictTypePageVO> queryDictType(DictTypeQuery query);

    /**
     * 新增类型，编码仅在未删除类型中检查重复，名称不要求唯一。
     *
     * @param dto 名称、编码和备注
     * @return 新生成的字典类型ID
     */
    JsonVO<Long> addDictType(DictTypeAddDTO dto);

    /**
     * 按ID修改名称和备注，编码及所属字典项保持不变。
     *
     * @param dto 类型ID、名称和备注
     * @return 修改是否成功
     */
    JsonVO<Boolean> modifyDictType(DictTypeModifyDTO dto);

    /**
     * 逻辑删除字典类型及其所属全部字典项，不因存在字典项而禁止删除。
     *
     * @param dictKeyId 需要删除的字典类型ID
     * @return 删除是否成功
     */
    JsonVO<Boolean> removeDictType(Long dictKeyId);
}
