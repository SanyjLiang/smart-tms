package com.zeroone.star.bizoffice.controller.enterprise.flowconfig;

import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.enterprise.flowconfig.IFlowConfigService;
import com.zeroone.star.bizoffice.service.enterprise.flowconfig.IFlowTaskService;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig.FlowConfigDTO;
import com.zeroone.star.project.j4.bizoffice.enterprise.flowconfig.FlowConfigApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowListVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * <p>
 * 描述：流程配置管理控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
@RestController
@RequestMapping("/enterprise/flowconfig")
@Tag(name = "流程配置", description = "流程配置管理相关接口")
public class FlowConfigController implements FlowConfigApis {

    @Resource
    private IFlowConfigService flowConfigService;

    @Resource
    private IFlowTaskService flowTaskService;

    /**
     * 获取流程配置列表
     * @return 返回流程配置列表
     */
    @Override
    @GetMapping("/query-flow-list")
    @Operation(summary = "获取流程配置列表",
            description = "返回全部审批流程模板的概要列表（流程ID、流程名称、流程类型），按流程类型升序，用于流程配置页展示")
    public JsonVO<List<FlowListVO>> queryFlowList() {
        return JsonVO.success(flowConfigService.queryFlowList());
    }

    /**
     * 获取流程配置详情
     * @param flowId 流程ID(数据库表中flow_id)
     * @return 返回流程配置详情列表
     */
    @Override
    @GetMapping("/query-flow-detail")
    @Operation(summary = "获取流程配置详情",
            description = "按流程ID查询当前企业在该流程下的节点配置，返回节点顺序、审核人/审核角色等明细，用于流程配置页展开；"
                    + "模板不存在返回404，企业尚未配置时返回流程信息与空节点列表，"
                    + "节点按登录员工所属企业隔离（未登录401，无法唯一对应企业403）")
    public JsonVO<List<FlowDetailVO>> queryFlowDetail(
            @Parameter(description = "流程配置ID（数据库 flow_id）", required = true, example = "1")
            @RequestParam("flowId") Long flowId) {
        return JsonVO.success(flowTaskService.queryFlowDetail(flowId));
    }

    /**
     * 修改流程配置
     * @param dto 流程配置DTO
     * @return 返回操作结果
     */
    @Override
    @OperateLog(module = "流程配置", content = "修改流程配置")
    @PutMapping("/modify-flow-config")
    @Operation(summary = "修改流程配置",
            description = "保存指定流程的节点配置：按提交的节点列表覆盖该流程原有配置，节点顺序以列表顺序为准；"
                    + "仅覆盖当前企业在该流程下的节点（未登录401，无法唯一对应企业403），"
                    + "流程名称/类型为全局共享模板字段，修改后对所有企业生效")
    public JsonVO<Void> modifyFlowConfig(@Validated @RequestBody FlowConfigDTO dto) {
        flowConfigService.modifyFlowConfig(dto);
        return JsonVO.success(null);
    }
}
