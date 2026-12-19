package com.zeroone.star.tmsShipper.controller.PayControllers;

import com.zeroone.star.project.dto.j5.shipper.sgzj.ModifyPaymentWayDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.service.PayServices.IPaymentWayService_sgzj;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.PayApis.PayApis;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * <p>
 * 描述：货主银行账户相关接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 闪光炸鸡
 * @version 1.0.0
 */
@Tag(name = "收付款信息")
@RestController
public class PayControllers implements PayApis {

    @Resource
    private IPaymentWayService_sgzj paymentWayService;

    @Override
    @Operation(summary = "修改银行账户")
    @PutMapping("/modify-payment-way")
    public JsonVO<String> modifyPaymentWay(@RequestBody ModifyPaymentWayDTO modifyPaymentWayDTO) {
        if (paymentWayService.modifyPaymentWay(modifyPaymentWayDTO)) {
            return JsonVO.success("修改成功");
        }
        return JsonVO.fail("修改失败");
    }

    @Override
    @Operation(summary = "删除银行账户")
    @DeleteMapping("/remove-payment-way")
    public JsonVO<String> removePaymentWay(@RequestBody List<Long> ids) {
        if (paymentWayService.removePaymentWay(ids)) {
            return JsonVO.success("删除成功");
        }
        return JsonVO.fail("删除失败");
    }
}
