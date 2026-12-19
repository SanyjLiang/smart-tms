package com.zeroone.star.tmsShipper.controller.TraceReviewControllers;

import com.zeroone.star.project.dto.j5.shipper.ypkb.NewAddressAddDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.TraceReviewApis.TraceReviewApis_ypkb;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.ypkb.MailAddressVO;
import com.zeroone.star.tmsShipper.service.TraceReviewServices.TraceReviewService_ypkb;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.*;

import java.util.List;

@RestController
@Tag(name = "邮寄地址信息")
@RequiredArgsConstructor
public class TraceReviewController_ypkb implements TraceReviewApis_ypkb {

    private final TraceReviewService_ypkb traceReviewService;

    @Override
    @PostMapping("/addaddress")
    @Operation(summary = "添加邮寄信息")
    public JsonVO<String> add(@Valid @RequestBody NewAddressAddDTO newAddressAddDTO) {
        return traceReviewService.addMailAddress(newAddressAddDTO)
                ? JsonVO.success("新增成功")
                : JsonVO.fail("新增失败");    }

    @Override
    @GetMapping("/list")
    @Operation(summary = "获取邮寄信息列表")
    public JsonVO<List<MailAddressVO>> queryList(@RequestParam(value = "shipperId", required = true) Long shipperId) {
        return JsonVO.success(traceReviewService.queryListByShipperId(shipperId));
    }
}
