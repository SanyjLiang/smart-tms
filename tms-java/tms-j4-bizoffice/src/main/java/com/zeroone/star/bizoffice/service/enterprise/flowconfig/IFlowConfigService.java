package com.zeroone.star.bizoffice.service.enterprise.flowconfig;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.bizoffice.entity.enterprise.flowconfig.FlowDO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig.FlowConfigDTO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowListVO;

import java.util.List;

/**
 * <p>
 * 描述：流程配置服务（列表、修改）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author william
 * @version 1.0.0
 */
public interface IFlowConfigService extends IService<FlowDO> {

    /**
     * 获取流程配置列表
     * @return 流程配置列表
     */
    List<FlowListVO> queryFlowList();

    /**
     * 修改流程配置（覆盖式保存）
     * @param dto 流程配置DTO
     */
    void modifyFlowConfig(FlowConfigDTO dto);
}
