package com.zeroone.star.tmsShipper.controller.PayControllers;

import com.zeroone.star.project.dto.j5.shipper.ypkb.NewBankAddDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.PayApis.PayApi_ypkb;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.service.PayServices.PayService_ypkb;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

@RestController
@Tag(name = "收付款信息")
@RequiredArgsConstructor
public class PayController_ypkb implements PayApi_ypkb {

    private final PayService_ypkb payService;

    @Override
    @PostMapping("/addBankAccount")
    @Operation(summary = "添加银行账户")
    public JsonVO<String> add(@Valid @RequestBody NewBankAddDTO newBankAddDTO) {
        return payService.addBankAccount(newBankAddDTO)
                ? JsonVO.success("新增成功")
                : JsonVO.fail("新增失败");
    }
}
