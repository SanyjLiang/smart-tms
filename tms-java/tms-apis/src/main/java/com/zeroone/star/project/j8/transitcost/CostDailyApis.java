package com.zeroone.star.project.j8.transitcost;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostDailyConfirmDTO;
import com.zeroone.star.project.dto.j8.transitcost.UpdateFreightDTO;
import com.zeroone.star.project.query.j8.transitcost.CostDailyQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.servlet.http.HttpServletResponse;
import jakarta.validation.Valid;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
/**
 * <p>
 * 描述：费用日报接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Featheriwit022
 * @version 1.0.0
 */
@Tag(name = "费用日报", description = "费用日报查询、确认、导出接口")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995，body.data 为 [字段名]提示"),
        @ApiResponse(responseCode = "9999", description = "业务失败，HTTP 200，body.code=9999，body.message 为失败原因"),
        @ApiResponse(responseCode = "9994", description = "服务器内部错误，HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
public interface CostDailyApis {

    @Operation(summary = "获取费用日报列表", description = "条件 + 分页查询")
    @GetMapping(value = "query-page", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<PageDTO<CostDailyVO>> queryPage(CostDailyQuery query);

    @Operation(summary = "确认费用日报", description = "批量确认费用日报")
    @PutMapping(value = "confirm", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> confirm(@RequestBody @Valid CostDailyConfirmDTO dto);

    @Operation(summary = "导出费用日报", description = "按条件导出费用日报")
    @ApiResponse(responseCode = "200", description = "Excel 文件流（成功）；失败时返回 JSON 错误结构 {code,message,data}，HTTP 状态仍为 200，请按 code 判断",
            content = @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                    schema = @Schema(type = "string", format = "binary")))
    @GetMapping("export")
    void export(CostDailyQuery query, HttpServletResponse response);

    @Operation(summary = "导出车辆流水明细", description = "按条件导出车辆流水明细")
    @ApiResponse(responseCode = "200", description = "Excel 文件流（成功）；失败时返回 JSON 错误结构 {code,message,data}，HTTP 状态仍为 200，请按 code 判断",
            content = @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                    schema = @Schema(type = "string", format = "binary")))
    @GetMapping("export-vehicle-flow")
    void exportVehicleFlow(CostDailyQuery query, HttpServletResponse response);

    @Operation(summary = "编辑运费",
            description = "修改运单应收运费（t_waybill.receive_amount）；已提交核算的运单不允许修改，会提示先撤销提交")
    @PutMapping(value = "update-freight", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> updateFreight(@RequestBody @Valid UpdateFreightDTO dto);
}