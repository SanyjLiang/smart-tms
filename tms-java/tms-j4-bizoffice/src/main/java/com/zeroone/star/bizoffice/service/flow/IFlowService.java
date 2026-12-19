package com.zeroone.star.bizoffice.service.flow;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.bizoffice.entity.flow.FlowInstanceDO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j4.bizoffice.flow.FlowInstanceQuery;
import com.zeroone.star.project.vo.j4.bizoffice.flow.FlowInstanceVO;

/**
 * <p>
 * 描述：审批流接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
public interface IFlowService extends IService<FlowInstanceDO> {

    /**
     * 条件+分页查询审批流实例列表
     * @param flowInstanceQuery 审批流实例查询条件
     * @return  审批流实例列表
     */
    PageDTO<FlowInstanceVO> listFlowInstances(FlowInstanceQuery flowInstanceQuery);
}
