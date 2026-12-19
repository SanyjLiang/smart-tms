package com.zeroone.star.project.j4.bizoffice.enterprise.flowconfig;

import com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig.FlowConfigDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowListVO;

import java.util.List;

/**
 * <p>
 * 描述：流程配置apis
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
public interface FlowConfigApis {

    /**
     * 获取流程配置列表
     * <p>返回当前企业已配置的审批流程列表，含流程ID、流程名称、流程类型等概要信息，用于流程配置页展示</p>
     * @return 返回流程配置列表
     */
    JsonVO<List<FlowListVO>> queryFlowList();

    /**
     * 获取流程配置详情
     * <p>按流程ID查询该流程下的全部节点配置，返回节点顺序、审核人/审核角色等明细，用于流程配置页展开</p>
     * @param flowId 流程配置ID(数据库表中flow_id)
     * @return 返回流程配置详情列表
     */
    JsonVO<List<FlowDetailVO>> queryFlowDetail(Long flowId);

    /**
     * 修改流程配置
     * <p>保存指定流程的节点配置：按提交的节点列表覆盖该流程原有配置，节点顺序以列表顺序为准</p>
     * @param dto 流程配置DTO
     * @return 返回操作结果
     */
    JsonVO<Void> modifyFlowConfig(FlowConfigDTO dto);
}
