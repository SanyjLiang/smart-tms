package com.zeroone.star.tmsShipper.controller.EmailAdressControllers;

import com.zeroone.star.project.dto.j5.shipper.UpdateShipperEmailDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.EmailAdressApis.updateEmailAddressApi;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.service.EmailAdressServices.EmailAddressService_yyzq;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RestController;

@Tag(name = "邮寄地址信息")
@RestController
public class updateEmailAddressController implements updateEmailAddressApi {
    @Resource
    private EmailAddressService_yyzq emailAddressService_yyzq;
    @Override
    @PutMapping("/update-email-address")
    @Operation(summary = "修改邮寄信息")
    public JsonVO<String> updateEmailAddress(UpdateShipperEmailDTO updateShipperEmailDTO) {
        int isUpdate = emailAddressService_yyzq.updateEmailAddress(updateShipperEmailDTO);
        return isUpdate > 0
                ? JsonVO.success("更新成功")
                : JsonVO.fail("更新失败，邮寄信息不存在");
    }
}
