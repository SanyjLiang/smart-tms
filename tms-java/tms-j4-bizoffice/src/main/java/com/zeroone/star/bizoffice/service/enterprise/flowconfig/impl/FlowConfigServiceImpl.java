package com.zeroone.star.bizoffice.service.enterprise.flowconfig.impl;

import cn.hutool.core.bean.BeanUtil;
import cn.hutool.json.JSONUtil;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.bizoffice.entity.enterprise.flowconfig.FlowDO;
import com.zeroone.star.bizoffice.entity.enterprise.flowconfig.FlowTaskDO;
import com.zeroone.star.bizoffice.mapper.enterprise.flowconfig.FlowConfigMapper;
import com.zeroone.star.bizoffice.mapper.enterprise.flowconfig.FlowTaskMapper;
import com.zeroone.star.bizoffice.service.enterprise.EnterpriseAccessService;
import com.zeroone.star.bizoffice.service.enterprise.flowconfig.IFlowConfigService;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig.FlowConfigDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig.FlowTaskDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig.TaskConfigDTO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowListVO;
import jakarta.annotation.Resource;
import org.springframework.beans.BeanUtils;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;
import org.springframework.web.server.ResponseStatusException;

import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：流程配置服务实现（列表、修改）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author william
 * @version 1.0.0
 */
@Service
public class FlowConfigServiceImpl extends ServiceImpl<FlowConfigMapper, FlowDO> implements IFlowConfigService {

    @Resource
    private FlowConfigMapper flowConfigMapper;

    @Resource
    private FlowTaskMapper flowTaskMapper;

    @Resource
    private EnterpriseAccessService enterpriseAccessService;

    /**
     * 获取流程配置列表
     * @return 流程配置列表
     */
    @Override
    public List<FlowListVO> queryFlowList() {
        //创建查询条件，按流程类型升序保证列表顺序稳定
        LambdaQueryWrapper<FlowDO> wrapper = Wrappers.lambdaQuery();
        wrapper.orderByAsc(FlowDO::getFlowType);

        //查询数据库
        List<FlowDO> flowDOList = flowConfigMapper.selectList(wrapper);

        //DO转VO
        return flowDOList.stream().map(flowDO -> {
            FlowListVO vo = new FlowListVO();
            BeanUtils.copyProperties(flowDO, vo);
            return vo;
        }).collect(Collectors.toList());
    }

    /**
     * 修改流程配置（覆盖式保存）
     * <p>t_flow 为全局共享模板，仅更新流程名称/类型；t_flow_task 按企业隔离，按提交的节点列表覆盖当前企业在该流程下的节点：
     * 节点顺序以列表顺序为准（按列表顺序插入生成递增主键，详情接口按主键升序返回），保存后节点主键全部重新生成，前端需重新查询详情。</p>
     * todo 该接口目前的测试将enterpriseId手动设置为1，等接入登录认证的接口之后，需要再测试从登录上下文获取enterpriseId是否成功；
     * @param dto 流程配置DTO
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public void modifyFlowConfig(FlowConfigDTO dto) {
        // 节点企业归属取自登录上下文，不接受前端传入；先解析租户，未登录/无企业映射时不产生任何写操作
        Long enterpriseId = enterpriseAccessService.getCurrentEnterpriseId();
        // 由于enterpriseId需要通过用户登录上下文获取，为了接口文档测试方便可以先将 enterpriseId 置为 1L
        //Long enterpriseId = 1L;

        // 校验流程模板并更新模板信息（t_flow 全局共享，名称/类型对所有企业生效）
        FlowDO flowDO = flowConfigMapper.selectById(dto.getFlowId());
        if (flowDO == null) {
            throw new ResponseStatusException(HttpStatus.NOT_FOUND, "流程配置不存在");
        }
        flowDO.setFlowName(dto.getFlowName());
        flowDO.setFlowType(dto.getFlowType());
        flowConfigMapper.updateById(flowDO);

        // 入参校验：null 视为漏传直接拒绝，空数组表示清空该企业在此流程下的节点
        List<FlowTaskDTO> taskList = dto.getTaskList();
        if (taskList == null) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "流程节点列表不能为空");
        }
        for (FlowTaskDTO taskDTO : taskList) {
            validateTask(taskDTO);
        }

        // 覆盖子表节点（先删后插）
        // 只删除该流程下当前企业的节点，避免误删其他企业的配置
        flowTaskMapper.delete(
                new LambdaQueryWrapper<FlowTaskDO>()
                        .eq(FlowTaskDO::getFlowId, dto.getFlowId())
                        .eq(FlowTaskDO::getEnterpriseId, enterpriseId)
        );

        // 遍历前端传入的节点列表，按列表顺序重新插入
        if (taskList.isEmpty()) {
            return;
        }
        // 记录保存前主键与新节点的映射，用于修正上级节点引用
        Map<Long, FlowTaskDO> oldIdToNewNode = new HashMap<>(taskList.size());
        for (FlowTaskDTO taskDTO : taskList) {
            FlowTaskDO taskDO = new FlowTaskDO();

            // taskConfig 在 DTO 中是对象，DO 中存 JSON 字符串，单独转换
            BeanUtil.copyProperties(taskDTO, taskDO, "taskConfig");

            // 全删全插，强制把旧的主键 ID 置空 否则 MyBatis-Plus 会认为是 update 操作，或者直接报主键冲突。
            taskDO.setTaskId(null);

            // 关联主表 flowId 与企业
            taskDO.setFlowId(dto.getFlowId());
            taskDO.setEnterpriseId(enterpriseId);

            // 上级任务ID：DTO 为 parentId，DO 列为 parentIds，先按原值写入，2.3 再重映射
            taskDO.setParentIds(taskDTO.getParentId());

            // 任务配置序列化为 JSON
            if (taskDTO.getTaskConfig() != null) {
                taskDO.setTaskConfig(JSONUtil.toJsonStr(taskDTO.getTaskConfig()));
            }

            // 按列表顺序逐条插入：主键随插入顺序递增，详情接口按主键升序即为列表顺序
            flowTaskMapper.insert(taskDO);

            if (taskDTO.getTaskId() != null) {
                oldIdToNewNode.put(taskDTO.getTaskId(), taskDO);
            }
        }

        // 修正上级节点引用：前端提交的 parentId 是保存前的旧主键，需替换为本次新生成的主键
        for (FlowTaskDTO taskDTO : taskList) {
            FlowTaskDO newNode = oldIdToNewNode.get(taskDTO.getTaskId());
            String oldParentId = taskDTO.getParentId();
            // 新增节点、未传上级或根节点（"0"）的，保持原值
            if (newNode == null || !StringUtils.hasText(oldParentId) || "0".equals(oldParentId)) {
                continue;
            }
            Long newParentTaskId = resolveNewParentTaskId(oldParentId, oldIdToNewNode);
            // 上级节点已被前端删除时按根节点（"0"）处理，不保留失效的旧主键
            String newParentValue = newParentTaskId == null ? "0" : String.valueOf(newParentTaskId);
            flowTaskMapper.update(null, Wrappers.<FlowTaskDO>lambdaUpdate()
                    .eq(FlowTaskDO::getTaskId, newNode.getTaskId())
                    .set(FlowTaskDO::getParentIds, newParentValue));
        }
    }

    /**
     * 校验任务类型
     * <p>任务类型：1开始 2审核 3网关 4抄送</p>
     * @param taskDTO 节点参数
     */
    private void validateTask(FlowTaskDTO taskDTO) {
        Integer taskType = taskDTO.getTaskType();
        if (taskType == null || taskType < 1 || taskType > 4) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "流程节点类型不合法");
        }
        if (taskDTO.getTaskConfig() != null) {
            validateTaskConfig(taskDTO.getTaskConfig());
        }
    }

    /**
     * 校验任务审批人配置
     * <p>handlerType：0所有人 1指定人员 2指定角色 3指定部门 4发起人部门主管 5发起人自己 6自定义服务</p>
     * <p>指定人员/角色/部门（1/2/3）必须填写审批人ID；自定义服务（6）必须填写服务标识；其余类型无需填写。</p>
     * <p>校验不通过统一提示“流程审批配置处理人填写异常”。</p>
     * @param taskConfig 任务审批人配置
     */
    private void validateTaskConfig(TaskConfigDTO taskConfig) {
        Integer handlerType = taskConfig.getHandlerType();
        // 类型缺失或超出约定范围
        if (handlerType == null || handlerType < 0 || handlerType > 6) {
            throw invalidHandlerConfig();
        }
        // 指定人员/角色/部门：审批人ID必填
        if (handlerType >= 1 && handlerType <= 3
                && (taskConfig.getConfigIdList() == null || taskConfig.getConfigIdList().isEmpty())) {
            throw invalidHandlerConfig();
        }
        // 自定义服务：服务标识必填
        if (handlerType == 6 && !StringUtils.hasText(taskConfig.getServiceName())) {
            throw invalidHandlerConfig();
        }
    }

    /**
     * 审批人配置填写异常
     * @return 400业务异常
     */
    private ResponseStatusException invalidHandlerConfig() {
        return new ResponseStatusException(HttpStatus.BAD_REQUEST, "流程审批配置处理人填写异常");
    }

    /**
     * 将保存前的上级节点主键转换为本次新生成的主键
     * @param oldParentId 保存前提交的上级节点ID
     * @param oldIdToNewNode 保存前主键与新节点的映射
     * @return 新上级节点主键，父节点不在本次列表中时返回null
     */
    private Long resolveNewParentTaskId(String oldParentId, Map<Long, FlowTaskDO> oldIdToNewNode) {
        Long oldParentTaskId;
        try {
            oldParentTaskId = Long.valueOf(oldParentId);
        } catch (NumberFormatException e) {
            // 非数字ID无法映射，视为无上级节点
            return null;
        }
        FlowTaskDO parentNode = oldIdToNewNode.get(oldParentTaskId);
        return parentNode == null ? null : parentNode.getTaskId();
    }
}
