package com.zeroone.star.project.j8.receivable;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.receivable.RocConfirmDto;
import com.zeroone.star.project.dto.j8.receivable.RocInvalidDto;
import com.zeroone.star.project.query.j8.receivable.RocExportQuery;
import com.zeroone.star.project.query.j8.receivable.RocQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.receivable.RocOrderVO;
import com.zeroone.star.project.vo.j8.receivable.RocShowVO;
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
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;

/**
 * <p>
 * 描述： 应收核算API接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 影
 * @version 1.0.0
 */
@Tag(name = "应收核算", description = "收款单列表、详情、确认核算、作废核算、导出")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995，body.data 为 [字段名]提示"),
        @ApiResponse(responseCode = "9999", description = "业务失败，HTTP 200，body.code=9999，body.message 为失败原因"),
        @ApiResponse(responseCode = "9994", description = "服务器内部错误，HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
public interface RocApis {

    @Operation(summary = "获取收款单列表")
    @GetMapping(value = "query-page", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<PageDTO<RocShowVO>> queryRocShowList(@Valid RocQuery query);

    @Operation(summary = "获取收款单详细信息")
    @GetMapping(value = "detail", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<RocOrderVO> getRocOrder(RocQuery query);

    @Operation(summary = "确认核算")
    @PutMapping(value = "confirm", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Long> rocConfirm(@RequestBody @Valid RocConfirmDto rocConfirmDto);

    @Operation(summary = "作废核算",
            description = "改用 POST：部分 HTTP 客户端/网关会丢弃 DELETE 的请求体，作废原因通过 JSON body 传递")
    @PostMapping(value = "void", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Long> rocInvalid(@RequestBody @Valid RocInvalidDto rocInvalidDto);

    @Operation(summary = "导出收款单")
    @ApiResponse(responseCode = "200", description = "Excel 文件流（成功）；失败时返回 JSON 错误结构 {code,message,data}，HTTP 状态仍为 200，请按 code 判断",
            content = @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                    schema = @Schema(type = "string", format = "binary")))
    @GetMapping("export-order")
    void exportRocOrder(RocQuery query, HttpServletResponse response);

    @Operation(summary = "导出财务开票")
    @ApiResponse(responseCode = "200", description = "Excel 文件流（成功）；失败时返回 JSON 错误结构 {code,message,data}，HTTP 状态仍为 200，请按 code 判断",
            content = @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                    schema = @Schema(type = "string", format = "binary")))
    @GetMapping("export-account")
    void exportRocAccountInvoice(RocExportQuery query, HttpServletResponse response);

    @Operation(summary = "导出对账明细")
    @ApiResponse(responseCode = "200", description = "Excel 文件流（成功）；失败时返回 JSON 错误结构 {code,message,data}，HTTP 状态仍为 200，请按 code 判断",
            content = @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                    schema = @Schema(type = "string", format = "binary")))
    @GetMapping("export-check")
    void exportRocCheckDetailed(RocExportQuery query, HttpServletResponse response);
}