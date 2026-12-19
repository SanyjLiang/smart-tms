package com.zeroone.star.bizoffice.service.enterprise.flowconfig.impl;

import cn.hutool.json.JSONUtil;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.bizoffice.entity.enterprise.flowconfig.FlowDO;
import com.zeroone.star.bizoffice.entity.enterprise.flowconfig.FlowTaskDO;
import com.zeroone.star.bizoffice.mapper.enterprise.flowconfig.FlowConfigMapper;
import com.zeroone.star.bizoffice.mapper.enterprise.flowconfig.FlowTaskMapper;
import com.zeroone.star.bizoffice.service.enterprise.EnterpriseAccessService;
import com.zeroone.star.bizoffice.service.enterprise.flowconfig.IFlowTaskService;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowTaskVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.TaskConfigVO;
import jakarta.annotation.Resource;
import org.springframework.beans.BeanUtils;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;
import org.springframework.web.server.ResponseStatusException;

import java.util.Collections;
import java.util.List;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：流程配置详情查询service（节点修改由 IFlowConfigService 覆盖式保存）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author william
 * @version 1.0.0
 */
@Service
public class FlowTaskServiceImpl extends ServiceImpl<FlowTaskMapper, FlowTaskDO> implements IFlowTaskService {

    @Resource
    private FlowTaskMapper flowTaskMapper;

    @Resource
    private FlowConfigMapper flowConfigMapper;

    @Resource
    private EnterpriseAccessService enterpriseAccessService;

    /**
     * 获取流程配置详情
     * <p>t_flow 为全局共享的流程模板表，t_flow_task 按企业隔离：
     * 模板不存在返回 404；企业尚未配置时返回流程信息 + 空节点列表。</p>
     * todo 该接口目前的测试将enterpriseId手动设置为1，等接入登录认证的接口之后，需要再测试从登录上下文获取enterpriseId是否成功；
     * @param flowId 流程ID
     * @return 流程配置详情（单元素列表，含节点列表）
     */
    @Override
    public List<FlowDetailVO> queryFlowDetail(Long flowId) {
        //查询流程模板（全局共享），flowId 不存在说明传入的模板ID非法
        FlowDO flowDO = flowConfigMapper.selectById(flowId);
        if (flowDO == null) {
            throw new ResponseStatusException(HttpStatus.NOT_FOUND, "流程配置不存在");
        }

        //节点按企业隔离：t_flow_task 中存在(flowId, enterpriseId)数据才表示企业已配置，无数据则为空列表
        // 由于enterpriseId需要通过用户登录上下文获取，为了接口文档测试方便可以先将 enterpriseId 置为 1L
        //Long enterpriseId = 1L;
        Long enterpriseId = enterpriseAccessService.getCurrentEnterpriseId();

        //创建节点查询条件，按主键升序保证节点顺序与保存时的列表顺序一致
        LambdaQueryWrapper<FlowTaskDO> wrapper = Wrappers.lambdaQuery();
        wrapper.eq(FlowTaskDO::getFlowId, flowId)
                .eq(FlowTaskDO::getEnterpriseId, enterpriseId)
                .orderByAsc(FlowTaskDO::getTaskId);

        //查询数据库
        List<FlowTaskDO> flowTaskDOList = flowTaskMapper.selectList(wrapper);

        //组装流程级VO：流程信息取主表，节点列表取子表
        FlowDetailVO vo = new FlowDetailVO();
        vo.setFlowId(flowDO.getFlowId());
        vo.setFlowType(flowDO.getFlowType());
        vo.setFlowName(flowDO.getFlowName());
        vo.setCreateTime(flowDO.getCreateTime());
        vo.setUpdateTime(flowDO.getUpdateTime());

        //节点DO转VO，parentIds 映射为 parentId；taskConfig 列存 JSON 字符串，转为对象返回，避免前端二次解析
        vo.setTaskList(flowTaskDOList.stream().map(flowTaskDO -> {
            FlowTaskVO taskVO = new FlowTaskVO();
            BeanUtils.copyProperties(flowTaskDO, taskVO);
            taskVO.setParentId(flowTaskDO.getParentIds());
            // 历史数据里可能存空串或非法 JSON，这两种情况都按未配置处理，不能让详情接口报错
            String configJson = flowTaskDO.getTaskConfig();
            if (StringUtils.hasText(configJson) && JSONUtil.isTypeJSONObject(configJson)) {
                taskVO.setTaskConfig(JSONUtil.toBean(configJson, TaskConfigVO.class));
            }
            return taskVO;
        }).collect(Collectors.toList()));

        return Collections.singletonList(vo);
    }
}
