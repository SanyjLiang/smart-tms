package com.zeroone.star.bizoffice.controller.flow;

import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.flow.ApprovalActionService;
import com.zeroone.star.project.dto.j4.bizoffice.flow.AddCommentDTO;
import com.zeroone.star.project.dto.j4.bizoffice.flow.AuditDTO;
import com.zeroone.star.project.j4.bizoffice.flow.ApprovalActionApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.flow.FlowInstanceDetailVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.RequiredArgsConstructor;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：审批列表接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author xiaojun
 * @version 1.0.0
 */
@RestController
@RequestMapping("/flow/instance")
@Tag(name = "审批列表", description = "审批列表与审批处理接口（分页查询、详情、审核、评论、撤销）")
@RequiredArgsConstructor
public class ApprovalActionController implements ApprovalActionApis {

    private final ApprovalActionService service;

    /**
     * 审核审批（支持批量）
     */
    @Operation(summary = "审核审批（支持批量）",
            description = "按流程实例任务ID批量审核：传 1 条为单条审核，传多条为批量审核；审批状态 3 通过、4 驳回，驳回时建议填写审核备注")
    @OperateLog(module = "审批处理", content = "审核审批单")
    @PutMapping("update-audit")
    @Override
    public JsonVO<Void> updateAudit(@Validated @RequestBody AuditDTO dto) {
        service.updateAudit(dto);
        return JsonVO.success(null);
    }

    /**
     * 获取审批详情
     */
    @Operation(summary = "获取审批详情",
            description = "按流程实例ID查询审批详情，返回审批单基本信息、审批时间线（各节点处理人与处理结果）及评论列表")
    @GetMapping("/{instanceId}/detail")
    @Override
    public JsonVO<FlowInstanceDetailVO> getDetail(
            @Parameter(description = "流程实例ID", required = true, example = "1")
            @PathVariable("instanceId") Long instanceId) {
        return JsonVO.success(service.getDetail(instanceId));
    }

    /**
     * 发布评论
     */
    @Operation(summary = "发布评论",
            description = "在指定流程实例的审批详情下追加一条评论；currentTaskId 取审批详情返回的当前节点ID")
    @OperateLog(module = "审批处理", content = "发布审批评论")
    @PostMapping("/comment")
    @Override
    public JsonVO<Void> addComment(@Validated @RequestBody AddCommentDTO comment) {
        service.addComment(comment);
        return JsonVO.success(null);
    }

    /**
     * 撤销审批
     */
    @Operation(summary = "撤销审批",
            description = "按路径中的流程实例ID撤销审批，仅发起人可撤销处于审核中的审批单；该 PUT 不携带请求体")
    @OperateLog(module = "审批处理", content = "撤销审批")
    @PutMapping("/{instanceId}/cancel")
    @Override
    public JsonVO<Void> cancel(
            @Parameter(description = "流程实例ID", required = true, example = "1")
            @PathVariable("instanceId") Long instanceId) {
        service.cancel(instanceId);
        return JsonVO.success(null);
    }
}
