package com.zeroone.star.tmsap.controller.GetPayListControllers;

import com.zeroone.star.project.j5.ap.GetPayListApis.GetPayOrderDetailApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.ap.TwT.PayOrderDetailVO;
import com.zeroone.star.tmsap.service.GetPayListServices.IGetPayListService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：获取付款单详细信息控制层
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j5-ap
 * @version 1.0.0
 */
@RestController
@Tag(name = "公用接口")
public class PayOrderDetailController implements GetPayOrderDetailApis {

    @Resource
    private IGetPayListService payOrderService;

    /**
     * 获取付款单详细信息（含付款、收款、费用项明细）
     *
     * @param payOrderId 付款单id
     * @return 付款单详细信息，不存在时返回失败提示
     */
    @Override
    @GetMapping("/pay-order/detail")
    @Operation(summary = "获取付款单详细信息")
    public JsonVO<PayOrderDetailVO> getPayOrderDetail(
            @Parameter(description = "付款单id") @RequestParam("payOrderId") Long payOrderId) {
        PayOrderDetailVO detail = payOrderService.getDetail(payOrderId);
        return detail == null ? JsonVO.fail("付款单不存在") : JsonVO.success(detail);
    }
}
