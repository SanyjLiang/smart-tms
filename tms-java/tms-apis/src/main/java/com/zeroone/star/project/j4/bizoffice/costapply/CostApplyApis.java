package com.zeroone.star.project.j4.bizoffice.costapply;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.costapply.CostApplyAddDTO;
import com.zeroone.star.project.query.j4.bizoffice.costapply.CostApplyQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.costapply.CostApplyVO;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.Size;
import org.springframework.web.bind.annotation.RequestBody;

import java.util.List;

/**
 * <p>
 * 描述：费用申请接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Seven
 * @version 1.0.0
 */
public interface CostApplyApis {

    /**
     * 新建费用申请
     * <p>提交一张费用申请单：申请日期、所属部门、申请人、备注与费用明细行；
     * 明细行合计金额即本次申请金额，明细行为空时不允许提交</p>
     *
     * @param costApplyAddDTO 费用申请新增数据传输对象，包含申请基本信息及明细列表
     * @return 操作结果
     */
    JsonVO<Void> addCostApply(@RequestBody CostApplyAddDTO costApplyAddDTO);

    /**
     * 审核通过费用申请（支持批量）
     * <p>按申请单ID批量把费用申请置为审核通过，单次最多 100 条；
     * 返回未处理成功的申请编号，全部成功时为空列表</p>
     *
     * @param applyIds 费用申请单ID集合，单次最多 100 条
     * @return 未审核通过的申请编号集合，全部成功时为空列表
     */
    JsonVO<List<String>> reviewApproveCostApply(
            @NotEmpty(message = "请选择要审核的费用申请")
            @Size(min = 1, max = 100, message = "单次最多审核100条费用申请，并且至少选择一条")
            @RequestBody List<Long> applyIds);

    /**
     * 审核拒绝费用申请（支持批量）
     * <p>按申请单ID批量把费用申请置为审核拒绝，单次最多 100 条；
     * 返回未处理成功的申请编号，全部成功时为空列表</p>
     *
     * @param applyIds 费用申请单ID集合，单次最多 100 条
     * @return 未拒绝成功的申请编号集合，全部成功时为空列表
     */
    JsonVO<List<String>> reviewRejectCostApply(
            @NotEmpty(message = "请选择要审核的费用申请")
            @Size(min = 1, max = 100, message = "单次最多审核100条费用申请，并且至少选择一条")
            @RequestBody List<Long> applyIds);

    /**
     * 获取费用列表（条件+分页）
     * <p>按关键字（费用编号）、申请日期区间、部门名称筛选后分页返回费用申请主表数据；
     * 申请日期参数格式为 yyyy-MM-dd</p>
     *
     * @param query 查询条件（含分页参数）
     * @return 费用申请主表分页数据
     */
    JsonVO<PageDTO<CostApplyVO>> queryCostApplyList(CostApplyQuery query);

    /**
     * 获取费用详情
     * <p>按申请编号查询，返回费用申请主表信息与全部费用明细行</p>
     *
     * @param applyNo 申请编号
     * @return 费用明细，含明细行列表
     */
    JsonVO<CostApplyDetailVO> queryCostApplyDetail(String applyNo);

}