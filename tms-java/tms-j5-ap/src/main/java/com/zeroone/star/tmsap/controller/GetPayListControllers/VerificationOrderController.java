package com.zeroone.star.tmsap.controller.GetPayListControllers;

import com.zeroone.star.project.dto.j5.ap.straw.OrderVerificationDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsap.service.GetPayListServices.VerificationOrderService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.ResponseBody;
import org.springframework.web.bind.annotation.RestController;

@RestController
@Tag(name = "公用接口")
public class VerificationOrderController {
    @Resource
    private VerificationOrderService verificationOrderService;
    /**
     * 核销付款单
     * @param orderVerificationDTO 核销付款单DTO
     * @return 核销结果
     */
    @PutMapping("/verification-order")
    @ResponseBody
    @Operation(summary = "核销付款单(支持批量)")
    public JsonVO<String> verificationOrder(@RequestBody @Validated OrderVerificationDTO orderVerificationDTO) {
        verificationOrderService.verify(orderVerificationDTO);
        return JsonVO.success("核销成功");
    }
}
