package com.zeroone.star.project.j8.receivable;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.receivable.VerificationDTO;
import com.zeroone.star.project.dto.j8.receivable.VerificationVoidDTO;
import com.zeroone.star.project.query.j8.receivable.ReceiveOrderQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.receivable.TotalVerificationVO;
import com.zeroone.star.project.vo.j8.receivable.VerificationVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.Parameter;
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
 * 描述：应收核销 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Tag(name = "应收核销", description = "待核销列表、金额统计、确认核销、批量核销、导出、作废")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995，body.data 为 [字段名]提示"),
        @ApiResponse(responseCode = "9999", description = "业务失败，HTTP 200，body.code=9999，body.message 为失败原因"),
        @ApiResponse(responseCode = "9994", description = "服务器内部错误，HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
public interface VerificationApis {

    /**
     * 待核销列表：查的是"未核销完的收款单"
     */
    @Operation(summary = "获取应收核销列表",
            description = "条件 + 分页查询待核销的收款单。传 verificationFlag=0 只查未核销完的；"
                    + "支持按收款单号、货主、运单号、销售、客服、账期、业务日期、三个状态筛选")
    @GetMapping(value = "query-page", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<PageDTO<VerificationVO>> queryPage(ReceiveOrderQuery query);

    /**
     * 金额统计：跟列表同一个筛选条件，返回 4 个汇总金额
     */
    @Operation(summary = "获取应收核销金额统计",
            description = "按与列表相同的条件统计：应收总额、已核销金额、未核销余额、逾期金额")
    @GetMapping(value = "stat", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<TotalVerificationVO> stat(ReceiveOrderQuery query);

    /**
     * 确认核销：单张收款单
     */
    @Operation(summary = "确认核销",
            description = "对单张收款单核销。前置条件："
                    + "① 收款单已核算；"
                    + "② 不需要开票，或开票状态为已开票；"
                    + "③ 本次核销金额 ≤ 待核销金额。"
                    + "核销后累计金额达到应收总额时，核销状态置为已核销")
    @PutMapping(value = "confirm", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> confirm(@RequestBody @Valid VerificationDTO dto);

    /**
     * 批量核销：一次核销多张收款单
     */
    @Operation(summary = "批量核销",
            description = "多张收款单一次性核销。要求："
                    + "① 必须是同一货主、同一企业；"
                    + "② 本次核销金额必须等于所选收款单的待核销金额合计；"
                    + "③ 所选收款单必须都是未核销状态")
    @PutMapping(value = "batch-confirm", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> batchConfirm(@RequestBody @Valid VerificationDTO dto);

    /**
     * 导出：按条件导出 Excel，不分页
     */
    @Operation(summary = "导出核销明细",
            description = "按与列表相同的筛选条件导出核销明细 Excel，不分页")
    @ApiResponse(responseCode = "200", description = "Excel 文件流（成功）；失败时返回 JSON 错误结构 {code,message,data}，HTTP 状态仍为 200，请按 code 判断",
            content = @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                    schema = @Schema(type = "string", format = "binary")))
    @GetMapping("export")
    void export(ReceiveOrderQuery query,
                @Parameter(hidden = true) HttpServletResponse response);

    /**
     * 作废：撤销该收款单的核销，核销状态回退
     */
    @Operation(summary = "作废核销",
            description = "撤销指定收款单的核销：删除其核销记录，核销状态回退为未核销，"
                    + "收款单重新回到待核销列表。作废原因必填")
    @PutMapping(value = "void", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> voidVerification(@RequestBody @Valid VerificationVoidDTO dto);
}