package com.zeroone.star.tmsShipper.controller.EmailAdressControllers;

import com.zeroone.star.project.j5.shipper.ShipperManageApis.EmailAdressApis.deleteEmailAddressApi;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.service.EmailAdressServices.EmailAddressService_yyzq;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.RestController;

@Tag(name = "邮寄地址信息")
@RestController
public class deleteEmailAddressController implements deleteEmailAddressApi {
    @Resource
    private EmailAddressService_yyzq emailAddressService_yyzq;
    @Override
    @DeleteMapping("/delete-email-address")
    @Operation(summary = "删除邮寄信息")
    public JsonVO<String> deleteEmailAddress(Integer shipperEmailId) {
        if (shipperEmailId == null) {
            return JsonVO.fail("参数不完整");
        }
        int isDelete = emailAddressService_yyzq.deleteEmailAddress(shipperEmailId);
        if (isDelete == 0) {
            return JsonVO.fail("删除失败，邮寄信息不存在");
        }
        return JsonVO.success("删除成功");
    }
}
