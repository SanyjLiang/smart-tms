package com.zeroone.star.tmsap.controller.AccountApplyControllers;

import com.zeroone.star.project.dto.j5.ap.TwT.PayOrderCreateDTO;
import com.zeroone.star.project.j5.ap.AccountApplyApis.CreatePayOrderApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsap.service.GetPayListServices.IGetPayListService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：新增付款单控制层
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j5-ap
 * @version 1.0.0
 */
@RestController
@Tag(name = "公用接口")
public class CreatePayOrderController implements CreatePayOrderApis {

    @Resource
    private IGetPayListService payOrderService;

    /**
     * 新增付款单（保存主表及付款、收款、费用项明细）
     *
     * @param dto 新增付款单参数
     * @return 新建付款单id
     */
    @Override
    @PostMapping("/pay-order/create")
    @Operation(summary = "新增付款单")
    public JsonVO<Long> createPayOrder(@RequestBody PayOrderCreateDTO dto) {
        return JsonVO.success(payOrderService.createPayOrder(dto));
    }
}
