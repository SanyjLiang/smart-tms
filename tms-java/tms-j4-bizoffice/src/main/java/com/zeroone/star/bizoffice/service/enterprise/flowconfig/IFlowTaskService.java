package com.zeroone.star.bizoffice.service.enterprise.flowconfig;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.bizoffice.entity.enterprise.flowconfig.FlowTaskDO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowDetailVO;

import java.util.List;

/**
 * <p>
 * 描述：流程配置详情查询服务（节点修改由 IFlowConfigService 覆盖式保存）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author william
 * @version 1.0.0
 */
public interface IFlowTaskService extends IService<FlowTaskDO> {

    /**
     * 获取流程配置详情
     * @param flowId 流程ID
     * @return 流程配置详情（单元素列表，含节点列表）
     */
    List<FlowDetailVO> queryFlowDetail(Long flowId);
}
