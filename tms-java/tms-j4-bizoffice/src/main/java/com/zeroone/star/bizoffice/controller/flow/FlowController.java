package com.zeroone.star.bizoffice.controller.flow;

import com.zeroone.star.bizoffice.service.flow.IFlowService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.j4.bizoffice.flow.FlowApis;
import com.zeroone.star.project.query.j4.bizoffice.flow.FlowInstanceQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.flow.FlowInstanceVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.RequiredArgsConstructor;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：审批流相关接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
@RestController
@RequestMapping("/flow")
@RequiredArgsConstructor
@Tag(name = "审批列表", description = "审批列表与审批处理接口（分页查询、详情、审核、评论、撤销）")
public class FlowController implements FlowApis{

    private final IFlowService flowService;

    /**
     * 获取审批列表（条件+分页）
     * @param flowInstanceQuery 审批列表查询条件，由 Spring 从查询参数绑定并校验
     * @return 审批列表
     */
    @Operation(summary = "获取审批列表（条件+分页）",
            description = "按查询类型（1 待我处理、2 我收到的、3 我发起的）分页查询审批单；"
                    + "可叠加关键字（申请备注/申请人/审核单号/客商名称/司机信息）、流程类型、创建时间区间与审批状态筛选，审核状态传 0 表示全部")
    @GetMapping("/query-flow-instances")
    @Override
    //阿伟学长演示时用的是domain下提前定义好的PageDTO
    public JsonVO<PageDTO<FlowInstanceVO>> listFlowInstances(
            @Validated FlowInstanceQuery flowInstanceQuery) {

        return JsonVO.success(flowService.listFlowInstances(flowInstanceQuery));
    }
}
