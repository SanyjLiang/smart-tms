package com.zeroone.star.project.j4.bizoffice.flow;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j4.bizoffice.flow.FlowInstanceQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.flow.FlowInstanceVO;

/**
 * <p>
 * 描述：审批流相关接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
public interface FlowApis {

    /**
     * 获取审批列表（条件+分页）
     * <p>按查询类型（1 待我处理、2 我收到的、3 我发起的）分页查询审批单；可叠加关键字
     * （申请备注/申请人/审核单号/客商名称/司机信息）、流程类型、创建时间区间与审批状态筛选，
     * 审核状态传 0 表示全部</p>
     * @param flowInstanceQuery 审批列表查询条件
     * @return 审批列表
     */
    JsonVO<PageDTO<FlowInstanceVO>> listFlowInstances(FlowInstanceQuery flowInstanceQuery);
}
