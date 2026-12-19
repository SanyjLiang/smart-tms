package com.zeroone.star.tmsShipper.controller.EmailAdressControllers;

import com.zeroone.star.project.j5.shipper.ShipperManageApis.EmailAdressApis.QueryMailAddressApi;
import com.zeroone.star.project.query.j5.shipper.sgzj.MailAddressQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.sgzj.GetMailAddressVO;

import com.zeroone.star.tmsShipper.service.EmailAdressServices.*;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;
@Tag(name = "邮寄地址信息")
@RestController
public class EmailAdressControllers implements QueryMailAddressApi {
    @Resource
    private IMailAddressService_sgzj mailAddressService;

    @Override
    @Operation(summary = "获取邮寄信息列表")
    @GetMapping("/query-mail-address")
    public JsonVO<List<GetMailAddressVO>> queryMailAddress(MailAddressQuery query) {
        return JsonVO.success(mailAddressService.queryMailAddress(query));
    }
}
