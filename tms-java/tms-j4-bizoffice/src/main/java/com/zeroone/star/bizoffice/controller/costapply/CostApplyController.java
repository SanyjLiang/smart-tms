package com.zeroone.star.bizoffice.controller.costapply;

import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.costapply.CostApplyService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.costapply.CostApplyAddDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j4.bizoffice.costapply.CostApplyApis;
import com.zeroone.star.project.query.j4.bizoffice.costapply.CostApplyQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;

import java.util.ArrayList;
import java.util.List;

/**
 * <p>
 * 描述：费用管理控制层
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Seven
 * @version 1.0.0
 */
@Validated
@RestController
@RequestMapping("/costapply")
@Tag(name = "费用管理", description = "费用申请的新建、审核与查询接口")
public class CostApplyController implements CostApplyApis {
    // 引入Service 接口
    @Autowired
    private CostApplyService costApplyService;


    /**
     * 新建费用申请
     */
    @Override
    @OperateLog(module = "费用管理", content = "新建费用申请")
    @Operation(summary = "新建费用",
            description = "提交一张费用申请单：申请日期、所属部门、申请人、备注与费用明细行；明细行合计金额即申请金额")
    @PostMapping("/add-cost-apply")
    public JsonVO<Void> addCostApply(@Validated @RequestBody CostApplyAddDTO costApplyAddDTO) {
        // 把前端传来的数据交给 Service 去处理
        costApplyService.createCostApply(costApplyAddDTO);
        return JsonVO.create(null, ResultStatus.SUCCESS);
    }

    /**
     * 审核通过费用申请（支持批量）
     *
     * @param applyIds 费用申请单ID集合，单次最多 100 条
     * @return 未审核通过的申请编号集合，全部成功时为空列表
     */
    @Override
    @OperateLog(module = "费用管理", content = "审核通过费用申请")
    @Operation(summary = "审核通过",
            description = "按费用申请单ID批量审核通过，单次最多 100 条；返回未处理成功的申请编号，全部成功时为空列表。" +
                    "【注意】若重复提交或单据状态不可审核，对应ID将作为失败项返回。")
    @PutMapping("/review-approve")
    public JsonVO<List<String>> reviewApproveCostApply(
            @Parameter(description = "费用申请单ID集合，单次最多100条", required = true, example = "[1, 2, 3]")
            @RequestBody List<Long> applyIds) {
        // 直接调用 Service 的批量处理方法，拿回失败的 ID 列表
        List<String> failedIds = costApplyService.batchAuditCostApply(applyIds, 2);
        return JsonVO.create(failedIds, ResultStatus.SUCCESS);
    }

    /**
     * 审核拒绝费用申请（支持批量）
     *
     * @param applyIds 费用申请单ID集合，单次最多 100 条
     * @return 未拒绝成功的申请编号集合，全部成功时为空列表
     */
    @Override
    @OperateLog(module = "费用管理", content = "审核拒绝费用申请")
    @Operation(summary = "审核拒绝",
            description = "按费用申请单ID批量审核拒绝，单次最多 100 条；返回未处理成功的申请编号，全部成功时为空列表。" +
                    "【注意】若重复提交或单据状态不可审核，对应ID将作为失败项返回。")
    @PutMapping("/review-reject")
    public JsonVO<List<String>> reviewRejectCostApply(
            @Parameter(description = "费用申请单ID集合，单次最多100条", required = true, example = "[1, 2, 3]")
            @RequestBody List<Long> applyIds) {
        // 直接调用 Service 的批量处理方法，拿回失败的 ID 列表
        List<String> failedIds = costApplyService.batchAuditCostApply(applyIds, 3);
        return JsonVO.create(failedIds, ResultStatus.SUCCESS);
    }

    @Override
    @Operation(summary = "获取费用列表（条件+分页）",
            description = "按关键字（费用编号）、申请日期区间、部门名称筛选并分页，返回费用申请主表数据；日期格式 yyyy-MM-dd")
    @GetMapping("/query-costapply-list")
    public JsonVO<PageDTO<CostApplyVO>> queryCostApplyList(@Validated CostApplyQuery query) {
        PageDTO<CostApplyVO> result = costApplyService.queryCostApplyList(query);
        return JsonVO.success(result);
    }

    @Override
    @Operation(summary = "获取费用详情",
            description = "按申请编号查询费用申请详情，返回主表信息与全部费用明细行")
    @GetMapping("/query-costapply-detail")
    public JsonVO<CostApplyDetailVO> queryCostApplyDetail(
            @Parameter(description = "费用申请编号", required = true, example = "SQ20261119001")
            @RequestParam("applyNo") String applyNo) {
        CostApplyDetailVO result = costApplyService.costApplyDetail(applyNo);
        return JsonVO.success(result);
    }
}
