package com.zeroone.star.project.j8.receivable;

import com.zeroone.star.project.dto.j8.receivable.SubmitAndInvoiceDTO;
import com.zeroone.star.project.dto.j8.receivable.SubmitSettlementDTO;
import com.zeroone.star.project.query.j8.receivable.SubmitSettlementQuery;
import com.zeroone.star.project.vo.JsonVO;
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
 * 描述：提交核算 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author wumeng
 * @version 1.0.0
 */
@Tag(name = "提交核算", description = "提交核算（无需开票）、提交核算并开票（登记开票申请）、导出待提交运单")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995，body.data 为 [字段名]提示"),
        @ApiResponse(responseCode = "9999", description = "业务失败，HTTP 200，body.code=9999，body.message 为失败原因"),
        @ApiResponse(responseCode = "9994", description = "服务器内部错误，HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
public interface SubmitSettlementApis {

    /**
     * 提交核算：本批运单无需开票，只进入收款单归集与核算流程
     */
    @Operation(summary = "提交核算（无需开票）",
            description = "批量提交运单进入应收核算，本批运单不开发票。前置条件："
                    + "① 运单存在且未作废（waybill_status=50 为作废）；"
                    + "② 运单状态为运输完成（waybill_status=30）；"
                    + "③ audit_status 为审核通过（码值按运单服务约定）；"
                    + "④ 应收金额大于 0（优先取 t_waybill.receive_amount，为 0 时回退 "
                    + "t_waybill_receive_cost 明细合计）；"
                    + "⑤ 整批属于同一货主、同一企业；"
                    + "⑥ submit_receive_flag=0，已提交的静默跳过，全批都已提交则报错。"
                    + "落库语义：按「企业 + 货主 + 账期（businessDate 所在月份）」归集收款单，"
                    + "同组待对账（check_status=1）的收款单乐观锁并入，否则新建；"
                    + "收款单 make_invoice_flag 写 0，不写开票信息（t_receive_order_invoice）"
                    + "与邮寄信息（t_receive_order_mail_address）；"
                    + "回写运单 submit_receive_flag=1 并改写 business_date。"
                    + "整批在一个事务内，任一环节失败整批回滚，运单标记与收款单都不落库")
    @PutMapping(value = "submit", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> submit(@RequestBody @Valid SubmitSettlementDTO dto);

    /**
     * 提交并开票：不是执行开票，只是标识「需要开票」并登记开票申请与邮寄信息
     */
    @Operation(summary = "提交核算并开票（登记开票申请）",
            description = "走与「提交核算」同一条主流程，区别只有两处："
                    + "① 收款单 make_invoice_flag 写 1（并入已有收款单时只升不降，"
                    + "避免后到的无需开票批次把它抹成 0）；"
                    + "② 每张受影响的收款单登记一条开票信息与一条邮寄信息。"
                    + "本接口不执行实际开票：开票信息只写「待开票」状态（invoice_status=1，等于表默认值），"
                    + "不写发票号 invoice_number、开票时间 invoice_time、开票人 invoice_user_id 等实开字段，"
                    + "收款单 invoice_status 也不改写，实际开票与状态变更由后续「开票」环节完成。"
                    + "开票金额 invoiceAmount 可不传：不传时按本批运单应收合计回填，"
                    + "传入时必须大于 0 且不超过本批应收合计（支持部分开票）。"
                    + "前置条件与落库顺序同「提交核算」，整批同一货主、同一企业，"
                    + "受票方与邮寄信息必填项缺失返回 9995，任一环节失败整批回滚")
    @PutMapping(value = "submit-and-invoice", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> submitAndInvoice(@RequestBody @Valid SubmitAndInvoiceDTO dto);

    /**
     * 导出：按条件导出待提交核算的运单清单，不分页
     */
    @Operation(summary = "导出待提交核算运单",
            description = "按查询条件导出运单清单（Excel），不分页。"
                    + "常用筛选：submitReceiveFlag=0 只看待提交的")
    @ApiResponse(responseCode = "200", description = "Excel 文件流（成功）；失败时返回 JSON 错误结构 {code,message,data}，HTTP 状态仍为 200，请按 code 判断",
            content = @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                    schema = @Schema(type = "string", format = "binary")))
    @GetMapping("export")
    void export(SubmitSettlementQuery query,
                @Parameter(hidden = true) HttpServletResponse response);
}