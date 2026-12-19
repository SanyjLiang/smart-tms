package com.zeroone.star.tmsap.controller.UsePayControllers;

import com.zeroone.star.project.dto.j5.ap.ayou.CancelPayDTO;

import com.zeroone.star.project.j5.ap.UserPayApis.CancelPay;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsap.service.IPayOrderService_ayou;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

@RestController
@Tag(name = "应付现金")
public class CancelPayController implements CancelPay {

    @Resource
    private IPayOrderService_ayou payOrderService;

    @PutMapping("/pay-order/cancel")
    @Operation(summary = "作废应付")
    @Override
    public JsonVO<Long> cancelPayOrder(@Validated @RequestBody CancelPayDTO dto) {
        return JsonVO.success(payOrderService.cancelPayOrder(dto));
    }
}