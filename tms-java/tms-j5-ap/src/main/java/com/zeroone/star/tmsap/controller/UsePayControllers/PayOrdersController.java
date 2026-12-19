package com.zeroone.star.tmsap.controller.UsePayControllers;

import com.zeroone.star.project.dto.j5.ap.straw.PayOrderDTO;
import com.zeroone.star.project.j5.ap.AccountApplyApis.PayOrders;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsap.service.AccountApplyServices.PayOrdersService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RestController;

@RestController
@Tag(name = "应付现金")
public class PayOrdersController implements PayOrders {
    @Resource
    private PayOrdersService payOrdersService;
    @PutMapping("/pay-orders")
    @Operation(summary = "支付应付（支持批量）")
    public JsonVO<String> payOrders(@Validated PayOrderDTO payOrderDTO) {
        payOrdersService.payOrders(payOrderDTO);
        return JsonVO.success("支付成功");
    }
}