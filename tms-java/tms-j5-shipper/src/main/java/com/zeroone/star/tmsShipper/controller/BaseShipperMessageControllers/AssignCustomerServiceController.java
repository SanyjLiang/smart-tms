package com.zeroone.star.tmsShipper.controller.BaseShipperMessageControllers;

import com.zeroone.star.project.dto.j5.shipper.aoyu.AssignCustomerDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis.AssignCustomerService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.IShipperPrincipalService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 分配客服负责人控制器
 * </p>
 *
 * @author ayou
 * @since 2026-11-24
 */
@RestController
@Tag(name = "货主基础信息")
public class AssignCustomerServiceController implements AssignCustomerService {

    @Resource
    private IShipperPrincipalService shipperPrincipalService;

    @PutMapping("/shipper/principal")
    @Operation(summary = "分配客服负责人（支持批量）")
    @Override
    public JsonVO<Long> assignCustomerService(@Validated @RequestBody AssignCustomerDTO dto) {
        Long count = shipperPrincipalService.assignCustomerService(dto);
        return JsonVO.success(count);
    }
}
