package com.zeroone.star.project.j8.transitcost;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j8.transitcost.WaybillQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.WaybillVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;

/**
 * <p>
 * 描述：运单查询接口（提交核算页的运单列表）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Tag(name = "运单查询", description = "提交核算页的运单列表查询（条件 + 分页，34 列表头）")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995，body.data 为 [字段名]提示"),
        @ApiResponse(responseCode = "9999", description = "业务失败，HTTP 200，body.code=9999，body.message 为失败原因"),
        @ApiResponse(responseCode = "9994", description = "服务器内部错误，HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
public interface WaybillApis {

    /**
     * 运单列表查询：按页面 12 个筛选条件分页查询当前企业的运单
     */
    @Operation(summary = "运单列表查询（提交核算页）",
            description = "POST /waybill/query。支持运单号/箱号/货主/司机/车辆/运单状态/审核状态/"
                    + "提交核算状态/业务日期区间/关键字等条件；返回 34 列运单信息")
    @PostMapping(value = "/query",
            consumes = MediaType.APPLICATION_JSON_VALUE,
            produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<PageDTO<WaybillVO>> queryWaybill(@RequestBody @Valid WaybillQuery query);
}
