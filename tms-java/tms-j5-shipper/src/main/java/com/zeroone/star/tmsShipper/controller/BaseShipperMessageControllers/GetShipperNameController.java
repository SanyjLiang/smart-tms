package com.zeroone.star.tmsShipper.controller.BaseShipperMessageControllers;

import com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis.GetShipperNameApis;
import com.zeroone.star.project.query.j5.shipper.zzh.ShipperNameQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.zzh.ShipperNameVO;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.GetShipperNameService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;
import java.util.List;

@RestController
@Tag(name = "货主基础信息")
public class GetShipperNameController implements GetShipperNameApis {

    @Resource
    private GetShipperNameService getShipperNameService;

    @GetMapping("Shipper/Manage/GetShipperNames")
    @Operation(summary = "获取货主名称列表")
    @Override
    public JsonVO<List<ShipperNameVO>> queryShipperNames(ShipperNameQuery condition) {
        return JsonVO.success(getShipperNameService.getShipperName(condition));
    }
}
