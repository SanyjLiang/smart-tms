package com.zeroone.star.tmsShipper.controller.BaseShipperMessageControllers;

import com.zeroone.star.project.dto.j5.shipper.mzj.ShipperUpdateDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis.ShipperDetailedMsgApis_mzj;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.mzj.ShipperDetailVO;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.GetShipperDetailService_mzj;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.UpdateShipperDetailService_mzj;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.*;

/**
 * <p>
 * 描述：查询与更新货主控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Tag(name = "货主基础信息")
@RestController
public class ShipperDetailedMsgController_mzj implements ShipperDetailedMsgApis_mzj {

    @Resource
    private GetShipperDetailService_mzj getShipperDetailService;

    @Resource
    private UpdateShipperDetailService_mzj updateShipperDetailService;

    @GetMapping("/detail/{shipperId}")
    @Operation(summary = "获取货主详情",
            description = "根据货主id查询: 货主基础信息&业务关系&联系人/开票/银行/邮寄4个子表, 填充编辑框")
    @Override
    public JsonVO<ShipperDetailVO> getShipperMessage(@PathVariable("shipperId") Long shipperId) {
        return JsonVO.success(getShipperDetailService.getShipperDetailMessage(shipperId));
    }

    @PutMapping("/operate/{shipperId}")
    @Operation(summary = "修改货主",
            description = "修改: 货主基础信息&业务关系&联系人/开票/银行/邮寄4个子表")
    @Override
    public JsonVO<String> updateShipperMessage(@PathVariable("shipperId") Long shipperId,
                                               @RequestBody @Valid ShipperUpdateDTO dto) {
        updateShipperDetailService.updateShipperDetailMessage(shipperId, dto);
        return JsonVO.success("修改成功");
    }
}
