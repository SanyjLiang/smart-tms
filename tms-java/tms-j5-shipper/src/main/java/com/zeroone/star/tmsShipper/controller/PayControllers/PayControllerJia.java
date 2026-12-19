package com.zeroone.star.tmsShipper.controller.PayControllers;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.PayApis.PayApis_jia;
import com.zeroone.star.project.query.j5.shipper.jia.OaBankQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.jia.OaBankVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;
import com.zeroone.star.tmsShipper.service.PayServices.PayService;
import jakarta.annotation.Resource;

/**
 * <p>描述：收付款信息</p>
 */
@RestController
@Tag(name = "收付款信息")
public class PayControllerJia implements PayApis_jia {

    @Resource
    private PayService payService;

    @Operation(summary = "获取银行账户列表")
    @GetMapping("bank-account-list")
    @Override
    public JsonVO<PageDTO<OaBankVO>> getBankAccountList(OaBankQuery query) {

        return JsonVO.success(payService.getBankAccountList(query));
    }
}
