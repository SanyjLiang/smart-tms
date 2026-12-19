package com.zeroone.star.tmsShipper.controller.ContactShipperControllers;

import com.zeroone.star.project.j5.shipper.ShipperManageApis.ContactShipperApis.ContactApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.entity.ShipperContact;
import com.zeroone.star.tmsShipper.service.ShipperContactService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * @author 严家星
 * @version 1.0.0
 * @date 2026/11/21
 */
@Slf4j
@RestController
@Tag(name = "联系人信息")
public class ContactController implements ContactApis {

    @Resource
    private ShipperContactService shipperContactService;

    @DeleteMapping("/contact/delete")
    @Override
    @Operation(summary = "删除联系人", description = "根据联系人ID删除联系人（逻辑删除）")
    @Parameter(name = "contactId", description = "联系人ID", required = true)
    public JsonVO<String> deleteContact(Integer contactId) {
        if (contactId == null) {
            return JsonVO.fail("联系人ID不能为空");
        }
        ShipperContact contact = shipperContactService.getById(contactId);
        if (contact == null) {
            return JsonVO.fail("联系人不存在或已被删除");
        }
        boolean removed = shipperContactService.removeById(contactId);
        if (!removed) {
            log.error("删除联系人失败，contactId={}", contactId);
            return JsonVO.fail("删除联系人失败");
        }
        log.info("删除联系人成功，contactId={}", contactId);
        return JsonVO.success("删除成功");
    }
}