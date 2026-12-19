package com.zeroone.star.project.j8.receivable;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceApplyDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceModifyDTO;
import com.zeroone.star.project.dto.j8.receivable.InvoiceVoidDTO;
import com.zeroone.star.project.query.j8.receivable.InvoiceQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.receivable.InvoiceVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
/**
 * <p>
 * 描述：开票接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Violet Evergarden
 * @version 1.0.0
 */

@Tag(name = "申请开票", description = "开票申请列表、开票、作废、修改")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995，body.data 为 [字段名]提示"),
        @ApiResponse(responseCode = "9999", description = "业务失败，HTTP 200，body.code=9999，body.message 为失败原因"),
        @ApiResponse(responseCode = "9994", description = "服务器内部错误，HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
public interface InvoiceApis {

    @Operation(summary = "获取开票列表", description = "按条件分页查询开票信息")
    @GetMapping(value = "query-page", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<PageDTO<InvoiceVO>> queryPage(InvoiceQuery query);

    @Operation(summary = "开票", description = "对收款单开票，支持批量")
    @PutMapping(value = "apply", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> apply(@RequestBody @Valid InvoiceApplyDTO dto);

    @Operation(summary = "作废开票申请", description = "作废开票申请，支持批量")
    @PutMapping(value = "void-apply", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> voidApply(@RequestBody @Valid InvoiceVoidDTO dto);

    @Operation(summary = "修改开票信息", description = "修改已有的开票信息")
    @PutMapping(value = "modify", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> modify(@RequestBody @Valid InvoiceModifyDTO dto);
}