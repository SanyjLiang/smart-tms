package com.zeroone.star.project.j8.transitcost;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostAuditApproveDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostAuditDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostRelateWaybillDTO;
import com.zeroone.star.project.query.j8.transitcost.CostAuditQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.CostAuditVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;

/**
 * <p>
 * 描述：费用审核API接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 七洛1037
 * @version 1.0.0
 */
@Tag(name = "费用审核", description = "费用列表查询、新增/修改/删除费用、批量审核、关联/取消关联运单")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995，body.data 为 [字段名]提示"),
        @ApiResponse(responseCode = "9999", description = "业务失败，HTTP 200，body.code=9999，body.message 为失败原因"),
        @ApiResponse(responseCode = "9994", description = "服务器内部错误，HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
public interface CostAuditApis {

    /**
     * 获取费用列表
     * @param query 查询条件
     * @return 费用分页列表
     */
    @Operation(summary = "获取费用列表", description = "条件 + 分页查询，日期范围按上报时间")
    @GetMapping(value = "query-page", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<PageDTO<CostAuditVO>> queryPage(CostAuditQuery query);

    /**
     * 新增费用
     * @param dto 新增数据
     * @return 新增结果
     */
    @Operation(summary = "新增费用", description = "六类费用单据共用，moduleType 区分类型；管理端补录与司机端上报同口")
    @PostMapping(value = "add", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Long> add(@RequestBody @Valid CostAuditDTO dto);

    /**
     * 修改费用
     * @param dto 修改数据
     * @return 修改结果
     */
    @Operation(summary = "修改费用", description = "仅待审核状态可编辑，tabulationId 必传；运单工资已确认则拒绝")
    @PutMapping(value = "modify", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> modify(@RequestBody @Valid CostAuditDTO dto);

    /**
     * 删除费用
     * @param id 费用列表ID
     * @return 删除结果
     */
    @Operation(summary = "删除费用", description = "已审核通过的费用删除前回退余额联动；运单工资已确认则拒绝")
    @DeleteMapping(value = "remove/{id}", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> remove(@PathVariable("id") Long id);

    /**
     * 审核费用（批量）
     * @param dto 审核入参
     * @return 审核结果
     */
    @Operation(summary = "审核费用", description = "单条或批量，一次最多15条；所选记录不得已处于目标状态；通过与驳回可往返改判，每次往返执行联动的正向/逆向")
    @PutMapping(value = "approve", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> approve(@RequestBody @Valid CostAuditApproveDTO dto);

    /**
     * 关联运单（批量）
     * @param dto 关联入参
     * @return 关联结果
     */
    @Operation(summary = "关联运单", description = "把未关联运单的费用挂到运单成本：校验运单未作废、同企业、费用司机与运单一致、运单工资未确认")
    @PutMapping(value = "relate-waybill", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> relateWaybill(@RequestBody @Valid CostRelateWaybillDTO dto);

    /**
     * 取消关联运单（批量）
     * @param dto 取消关联入参
     * @return 取消结果
     */
    @Operation(summary = "取消关联运单", description = "把误挂的费用摘回散账：运单工资未确认才可取消")
    @PutMapping(value = "cancel-waybill", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> cancelWaybill(@RequestBody @Valid CostRelateWaybillDTO dto);
}