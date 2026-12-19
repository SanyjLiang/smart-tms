package com.zeroone.star.project.j8.transitcost;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j8.transitcost.WeeklyCostQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.WeeklyCostDetailVO;
import com.zeroone.star.project.vo.j8.transitcost.WeeklyCostVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.servlet.http.HttpServletResponse;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.GetMapping;

import java.util.List;

/**
 * <p>
 * 描述：费用周报表接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j8
 * @version 1.0.0
 */
@Tag(name = "费用周报", description = "费用周报表查询、明细查询及导出接口")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995，body.data 为 [字段名]提示"),
        @ApiResponse(responseCode = "9999", description = "业务失败，HTTP 200，body.code=9999，body.message 为失败原因"),
        @ApiResponse(responseCode = "9994", description = "服务器内部错误，HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
public interface IWeeklyCostApi {

    @Operation(summary = "分页查询费用周报表列表", description = "按车辆和周度日期范围分页查询，未选择车辆时统计所有自有车")
    @GetMapping(value = "query-page", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<PageDTO<WeeklyCostVO>> queryPage(
            @Parameter(description = "费用周报查询条件", example = "{\"vehicleId\":1001,\"startDate\":\"2026-11-16\",\"endDate\":\"2026-11-22\"}") WeeklyCostQuery query);

    @Operation(summary = "导出费用周报表Excel", description = "按车辆和周度日期范围导出费用周报表")
    @ApiResponse(responseCode = "200", description = "Excel 文件流（成功）；失败时返回 JSON 错误结构 {code,message,data}，HTTP 状态仍为 200，请按 code 判断",
            content = @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                    schema = @Schema(type = "string", format = "binary")))
    @GetMapping("export")
    void export(
            @Parameter(description = "费用周报导出条件", example = "{\"vehicleId\":1001,\"startDate\":\"2026-11-16\",\"endDate\":\"2026-11-22\"}") WeeklyCostQuery query,
            @Parameter(hidden = true) HttpServletResponse response);

    @Operation(summary = "查询单辆车周度费用明细", description = "查询指定车辆在周度日期范围内的费用明细")
    @GetMapping(value = "detail", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<List<WeeklyCostDetailVO>> queryDetail(
            @Parameter(description = "单辆车周度费用明细查询条件", example = "{\"vehicleId\":1001,\"startDate\":\"2026-11-16\",\"endDate\":\"2026-11-22\"}") WeeklyCostQuery query);

    @Operation(summary = "导出费用明细Excel", description = "导出指定车辆在周度日期范围内的费用明细")
    @ApiResponse(responseCode = "200", description = "Excel 文件流（成功）；失败时返回 JSON 错误结构 {code,message,data}，HTTP 状态仍为 200，请按 code 判断",
            content = @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                    schema = @Schema(type = "string", format = "binary")))
    @GetMapping("export-detail")
    void exportDetail(
            @Parameter(description = "费用明细导出条件", example = "{\"vehicleId\":1001,\"startDate\":\"2026-11-16\",\"endDate\":\"2026-11-22\"}") WeeklyCostQuery query,
            @Parameter(hidden = true) HttpServletResponse response);
}