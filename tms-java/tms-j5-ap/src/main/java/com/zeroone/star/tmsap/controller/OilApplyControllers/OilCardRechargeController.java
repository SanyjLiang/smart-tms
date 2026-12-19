package com.zeroone.star.tmsap.controller.OilApplyControllers;

import com.zeroone.star.project.dto.j5.ap.ayou.OilCardRechargeDTO;
import com.zeroone.star.project.j5.ap.OilApplyApis.OilCardRecharge;
import com.zeroone.star.project.vo.JsonVO;
//import com.zeroone.star.tmsap.service.IPayOrderService;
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
@Tag(name = "应付油卡")
public class OilCardRechargeController implements OilCardRecharge {

    @Resource
    private IPayOrderService_ayou payOrderService;
    @PutMapping("/pay-order/oil-card/recharge")
    @Operation(summary = "充值油卡")
    @Override
    public JsonVO<Long> oilCardRecharge(@Validated @RequestBody OilCardRechargeDTO dto) {
        return JsonVO.success(payOrderService.oilCardRecharge(dto));
    }
}
