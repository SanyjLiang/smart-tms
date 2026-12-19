package com.zeroone.star.tmsShipper.controller.BaseShipperMessageControllers;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis.GetShipperListApis;
import com.zeroone.star.project.query.j5.shipper.zzh.ShipperListQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.zzh.ShipperListVO;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.GetShipperListService;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.GetShipperNameService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.*;

@RestController
@Tag(name = "货主基础信息")
public class GetShipperListController implements GetShipperListApis {

    @Resource
    private GetShipperListService getShipperListService;

    @Override
    @GetMapping("Shipper/Manage/GetShipperList")
    @Operation(summary = "获取货主列表（条件+分页））")
    public JsonVO<PageDTO<ShipperListVO>> queryShipperList(ShipperListQuery condition) {
        return JsonVO.success(getShipperListService.getShipperList(condition));
    }
}
