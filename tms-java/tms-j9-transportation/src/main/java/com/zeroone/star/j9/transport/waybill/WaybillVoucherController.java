package com.zeroone.star.j9.transport.waybill;

import com.zeroone.star.j9.transport.waybill.service.WaybillVoucherService;
import com.zeroone.star.project.dto.j9.waybill.voucher.VoucherDTO;
import com.zeroone.star.project.dto.j9.waybill.voucher.VoucherModifyDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.j9.waybill.WaybillVoucherApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillVoucherVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * 运单凭证控制器
 * 提供凭证的添加、修改、删除、查询接口
 */
@RestController
@Tag(name = "运单凭证", description = "运单凭证接口")
@RequestMapping("/waybill/voucher")
public class WaybillVoucherController implements WaybillVoucherApis {
    // 列表、详情、添加、修改、删除

    @Resource
    private WaybillVoucherService waybillVoucherService;

    @Operation(summary = "添加凭证", description = "为运单新增运输节点凭证")
    @PostMapping("/add")
    @Override
    public JsonVO<Long> addVoucher(@Valid @RequestBody VoucherDTO voucherDTO) {
        return JsonVO.success(waybillVoucherService.addVoucher(voucherDTO));
    }

    @Operation(summary = "修改凭证", description = "修改凭证附件、人车合影、磅单及位置信息")
    @PutMapping("/modify")
    @Override
    public JsonVO<Boolean> modifyVoucher(@Valid @RequestBody VoucherModifyDTO voucherModifyDTO) {
        return JsonVO.success(waybillVoucherService.modifyVoucher(voucherModifyDTO));
    }

    @Operation(summary = "删除凭证", description = "根据凭证ID删除凭证")
    @DeleteMapping("/remove/{id}")
    @Override
    public JsonVO<Boolean> removeVoucher(
            @Parameter(description = "凭证ID", required = true, example = "1")
            @PathVariable("id") Long id) {
        if (id == null || id <= 0) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID, "[id]凭证ID必须大于0");
        }
        return JsonVO.success(waybillVoucherService.removeVoucher(id));
    }

    @Operation(summary = "获取凭证列表", description = "根据运单ID查询该运单下的所有凭证")
    @GetMapping("/get-voucher-list-by-waybill-id/{waybillId}")
    @Override
    public JsonVO<List<WaybillVoucherVO>> getVoucherListByWaybillId(
            @Parameter(description = "运单ID", required = true)
            @PathVariable("waybillId") Long waybillId) {
        if (waybillId == null || waybillId <= 0) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID, "运单ID必须大于0");
        }
        return JsonVO.success(waybillVoucherService.listByWaybillId(waybillId));
    }

    @Operation(summary = "获取凭证详情", description = "根据凭证ID查询单条凭证详情")
    @GetMapping("/detail/{waybillVoucherId}")
    @Override
    public JsonVO<WaybillVoucherVO> getVoucherDetail(
            @Parameter(description = "凭证ID", required = true)
            @PathVariable("waybillVoucherId") Long waybillVoucherId) {
        if (waybillVoucherId == null || waybillVoucherId <= 0) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID, "凭证ID必须大于0");
        }
        return JsonVO.success(waybillVoucherService.getVoucherDetail(waybillVoucherId));
    }
}