package com.zeroone.star.j9.transport.waybill;

import com.zeroone.star.project.dto.j9.waybill.ModifyRouteDTO;
import com.zeroone.star.j9.transport.waybill.service.WaybillRouteService;
import jakarta.annotation.Resource;
import com.zeroone.star.project.dto.j9.waybill.UploadReceiptDTO;
import com.zeroone.star.project.j9.waybill.WaybillRouteApis;
import com.zeroone.star.project.query.j9.waybill.WaybillPathQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.waybill.ModifyRouteVO;
import com.zeroone.star.project.vo.j9.waybill.UploadReceiptVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillPathInfoVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.web.bind.annotation.*;

@RestController
@RequestMapping("/waybill")
@Tag(name = "运单路线", description = "运单路线与回单接口")
public class WaybillRouteController implements WaybillRouteApis {
    @Resource
    private WaybillRouteService waybillRouteService;
    // 路线信息、上传回单、修改路线
    @Override
    @Operation(summary = "上传回单", description = "提交运单ID与回单附件地址")
    @PostMapping("/upload-receipt")
    public JsonVO<UploadReceiptVO> uploadReceipt(
            @Valid @RequestBody UploadReceiptDTO dto) {
        return JsonVO.success(waybillRouteService.uploadReceipt(dto));
    }
    @Override
    @Operation(summary = "修改路线", description = "提交运单路线名称、距离和有序地点列表")
    @PutMapping("/modify-route")
    public JsonVO<ModifyRouteVO> modifyRoute(
            @Valid @RequestBody ModifyRouteDTO dto) {
        return JsonVO.success(waybillRouteService.modifyRoute(dto));
    }


    @Operation(summary = "获取运单路线信息",
            description = "根据运单ID获取修改运单路线表单所需的运单ID、运输距离和路线地点列表")
    @GetMapping("/path/info")
    @Override
    public JsonVO<WaybillPathInfoVO> getWaybillPathInfo(@Valid @ParameterObject WaybillPathQuery query) {
        return JsonVO.success(waybillRouteService.getWaybillPathInfo(query));
    }

}
