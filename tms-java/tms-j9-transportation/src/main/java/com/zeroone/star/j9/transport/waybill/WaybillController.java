package com.zeroone.star.j9.transport.waybill;

import com.zeroone.star.j9.transport.waybill.service.WaybillService;
import com.zeroone.star.project.dto.j9.waybill.*;
import com.zeroone.star.j9.transport.waybill.service.WaybillService;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j9.waybill.WaybillApis;
import com.zeroone.star.project.query.j9.waybill.WaybillExportQuery;
import com.zeroone.star.project.query.j9.waybill.WaybillPageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.waybill.FinishTransportVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillDetailVO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.j9.waybill.WaybillListVO;
import com.zeroone.star.j9.transport.waybill.service.WaybillService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.enums.ParameterIn;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.servlet.http.HttpServletResponse;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * 运单管理控制器。
 * 提供运单新增、修改、路线查询、回单、完成运输、导出、凭证及异常接口。
 */

@RestController
@RequiredArgsConstructor
@RequestMapping("/waybill")
@Tag(name = "运单管理", description = "运单核心接口")
public class WaybillController implements WaybillApis {
    // 列表、详情、新增、修改、审核、箱号、生成合同、作废、完成、导出

    private final WaybillService waybillService;



    @Operation(summary = "完成运输", description = "提交运单ID，完成运输")
    @PutMapping("/finish-transport")
    @Override
    public JsonVO<FinishTransportVO> finishTransport(
            @Valid @RequestBody FinishTransportDTO dto) {
        return JsonVO.success(waybillService.finishTransport(dto));
    }

    @Operation(summary = "新增运单",
            description = "接收订单分配数据，生成运单")
    @PostMapping("/add")
    @Override
    public JsonVO<String> addWaybill(@RequestBody @Valid WaybillAddDTO dto) {
        waybillService.addWaybill(dto);
        return JsonVO.success("新增成功");
    }

    @Operation(summary = "修改运单",
            description = "修改运单的结算方式、结算类型、运输方式、司机车辆和业务时间等信息")
    @PutMapping("/update")
    @Override
    public JsonVO<String> updateWaybill(@RequestBody @Valid WaybillUpdateDTO dto) {
        waybillService.updateWaybill(dto);
        return JsonVO.success("修改成功");
    }



    @Operation(summary = "导出运单", description = "按查询条件导出运单列表为 xlsx 文件；成功返回文件流，失败返回 JSON（用 Content-Type 区分）",
            responses = @ApiResponse(responseCode = "200", description = "成功返回 xlsx 文件流；失败返回 JSON 错误信息（JsonVO：code/message/data）",
                    content = {
                            @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                                    schema = @Schema(type = "string", format = "binary")),
                            @Content(mediaType = "application/json",
                                    schema = @Schema(implementation = JsonVO.class))
                    }))
    @GetMapping(value = "/export", produces = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet")
    @Override
    public void exportWaybill(@Valid @ParameterObject WaybillExportQuery query, HttpServletResponse response) {
        waybillService.exportWaybill(query, response);
    }





    /** {@inheritDoc} */
    @PostMapping("/query")
    @Operation(summary = "获取运单列表")
    @Override
    public JsonVO<PageDTO<WaybillListVO>> queryWaybillPage(@Valid @RequestBody WaybillPageQuery query) {
        return JsonVO.success(waybillService.listWaybills(query));
    }

    @GetMapping("/query-detail/{waybillId}")
    @Operation(summary = "获取运单详情")
    @Parameter(description = "运单唯一ID", name = "waybillId", in = ParameterIn.PATH, example = "1")
    @Override
    public JsonVO<WaybillDetailVO> queryWaybillDetail(@PathVariable("waybillId")  Long waybillId) {
        if (waybillId == null || waybillId <= 0) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "运单ID必须大于0");
        }
        WaybillDetailVO detail = waybillService.getWaybillDetail(waybillId);
        if (detail == null) {
            return JsonVO.create(null, ResultStatus.FAIL.getCode(), "运单不存在");
        }
        return JsonVO.success(detail);
    }



    @Operation(summary = "作废运单",
            description = "根据运单ID作废运单")
    @PutMapping("/modify-cancel-status/{waybillId}")
    @Override
    public JsonVO<String> modifyCancelStatus(
            @Parameter(description = "运单ID", required = true, example = "1001")
            @PathVariable("waybillId") Long waybillId) {
        if (waybillId == null || waybillId <= 0) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "运单ID必须大于0");
        }
        waybillService.modifyCancelStatus(waybillId);
        return JsonVO.success("运单作废成功");
    }


    @Operation(summary = "修改运单审核状态",
            description = "修改运单的审核状态，对应 t_waybill.audit_status")
    @PutMapping("/audit/update")
    @Override
    public JsonVO<String> updateWaybillAuditStatus(@RequestBody @Valid WaybillAuditUpdateDTO dto) {
        waybillService.updateWaybillAuditStatus(dto);
        return JsonVO.success("审核状态修改成功");
    }

    @Operation(summary = "修改箱号/铅封号",
            description = "修改运单的箱号和铅封号，对应 t_waybill.container_number、t_waybill.lead_seal_number")
    @PutMapping("/modify-lead-seal-container")
    @Override
    public JsonVO<String> updateLeadSealAndContainerNumber(@RequestBody @Valid WaybillLeadSealContainerUpdateDTO dto) {
        waybillService.updateLeadSealAndContainerNumber(dto);
        return JsonVO.success("箱号铅封号修改成功");
    }

    @Operation(
            summary = "生成合同",
            description = "根据选中的运单生成合同，运单号、订单号、货主、负责人由运单带出")
    @PostMapping("/add-contract")
    @Override
    public JsonVO<Long> addWaybillContract(
            @Valid @RequestBody WaybillContractCreateDTO dto) {
        return JsonVO.success(waybillService.addWaybillContract(dto));
    }
}
