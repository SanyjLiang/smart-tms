package com.zeroone.star.project.dto.j5.ap.straw;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.util.List;

/**
 * <p>
 * 描述：核销付款单DTO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author StrawBery
 * @version 1.0.0
 */
@Data
public class OrderVerificationDTO {
    @Schema(description = "订单号数组", example = "[\"TFK202603280018\",\"TFK202603280014\"]",
            requiredMode = Schema.RequiredMode.REQUIRED )
    @NotNull
    private List<String> orderNumbers;

    @Schema(description = "核销备注", example = "核销付款单")
    private String remark;

    //TODO 确认核销附件的类型，目前暂时用String代替
    @Schema(description = "核销附件", example = "attachment")
    private String attachment;
}
