package com.zeroone.star.tmsap.controller.AccountApplyControllers;

import com.zeroone.star.project.j5.ap.AccountApplyApis.UpdatePayOrderAuditStatusApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsap.enums.PayOrderAuditResult;
import com.zeroone.star.tmsap.service.GetPayListServices.IGetPayListService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.constraints.NotNull;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：修改付款单审核状态控制层
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j5-ap
 * @version 1.0.0
 */
@RestController
@Validated
@Tag(name = "公用接口")
public class UpdatePayOrderAuditStatusController implements UpdatePayOrderAuditStatusApis {

    @Resource
    private IGetPayListService payOrderService;

    /**
     * 修改付款单审核状态（审批流回调及其他模块调用）
     *
     * @param payOrderId  付款单id
     * @param auditStatus 目标审核状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销
     * @return 操作结果，失败时 message 给出原因（单据不存在、状态不合法、流转不允许、并发冲突）
     */
    @Override
    @PutMapping("/pay-order/audit-status")
    @Operation(summary = "修改付款单审核状态")
    public JsonVO<Void> updatePayOrderAuditStatus(
            @Parameter(description = "付款单id", required = true)
            @RequestParam("payOrderId") @NotNull(message = "付款单id不能为空") Long payOrderId,
            @Parameter(description = "审核状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销", required = true)
            @RequestParam("auditStatus") @NotNull(message = "审核状态不能为空") Integer auditStatus) {
        PayOrderAuditResult result = payOrderService.updateAuditStatus(payOrderId, auditStatus);
        return result.isSuccess() ? JsonVO.success(null) : JsonVO.fail(result.getMessage());
    }
}
