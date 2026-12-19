package com.zeroone.star.j9.transport.waybill;

import com.zeroone.star.j9.transport.waybill.service.WaybillExceptionService;

import com.zeroone.star.project.dto.j9.waybill.WaybillExceptionAddDTO;
import com.zeroone.star.project.j9.waybill.WaybillExceptionApis;
import com.zeroone.star.project.query.j9.waybill.WaybillExceptionQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillExceptionVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.web.bind.annotation.*;

import java.util.List;

@RestController
@RequestMapping("/waybill/exception")
@Tag(name = "运单异常", description = "运单异常接口")
public class WaybillExceptionController implements WaybillExceptionApis {

    private final WaybillExceptionService exceptionService;

    public WaybillExceptionController(WaybillExceptionService exceptionService) {
        this.exceptionService = exceptionService;
    }

    // 列表、新增
    /**
     * 根据运单ID获取异常列表。
     * @param query 运单异常查询条件
     * @return 运单异常列表
     */
    @Operation(summary = "获取运单异常列表", description = "根据运单ID获取异常记录,包含异常类型、异常描述、触发人和触发时间")
    @GetMapping("/query-list")
    @Override
    public JsonVO<List<WaybillExceptionVO>> getExceptionListByWaybillId(
            @Valid@ParameterObject WaybillExceptionQuery query) {

        return JsonVO.success(exceptionService.getExceptionListByWaybillId(query));
    }

    /**
     * 新增运单异常。
     * @param dto 运单异常信息
     * @return 新增异常记录的ID
     */
    @Operation(summary = "新增运单异常", description = "提交运单ID、异常类型和异常描述，新增一条运单异常记录")
    @PostMapping("/add")
    @Override
    public JsonVO<Long> addWaybillException(@Valid @RequestBody WaybillExceptionAddDTO dto) {

        return JsonVO.success(exceptionService.addWaybillException(dto));
    }
}
