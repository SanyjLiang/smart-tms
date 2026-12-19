package com.zeroone.star.bizoffice.mapper.costapply;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.bizoffice.entity.costapply.OaCostApplyItemDO;

import java.util.List;

/**
 * <p>
 * 描述：费用申请明细表 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Seven
 * @version 1.0.0
 */

public interface OaCostApplyItemMapper extends BaseMapper<OaCostApplyItemDO> {

    // 继承 BaseMapper 后，它自带了 insert、delete、update、select 等方法，直接拿来用
    int batchInsertItems(List<OaCostApplyItemDO> list);
}