package com.zeroone.star.tmsShipper.controller.TraceReviewControllers;

import com.zeroone.star.project.j5.shipper.ShipperManageApis.TraceReviewApis.ShipperTrackApis_mzj;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.mzj.ShipperTrackVO;
import com.zeroone.star.tmsShipper.service.TraceReviewServices.ShipperTrackService_mzj;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：货主跟进记录控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Tag(name = "跟进记录")
@RestController
public class ShipperTrackController_mzj implements ShipperTrackApis_mzj {

    @Resource
    ShipperTrackService_mzj shipperTrackService;

    @GetMapping("/track/detail/{trackId}")
    @Operation(summary = "查看货主跟进记录详情",
            description = "根据跟进记录id查询单条跟进记录, 含跟进人姓名与部门")
    @Override
    public JsonVO<ShipperTrackVO> getTrackDetail(@PathVariable("trackId") Long trackId) {
        return JsonVO.success(shipperTrackService.getShipperTrackMessage(trackId));
    }
}
