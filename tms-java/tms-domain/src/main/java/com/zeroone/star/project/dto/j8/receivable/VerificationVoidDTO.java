package com.zeroone.star.project.dto.j8.receivable;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：作废核销入参
 * </p>
 * <p>作废后删除该收款单的核销记录，核销状态回退为未核销</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@Schema(description = "作废核销入参")
public class VerificationVoidDTO {

    @Schema(description = "收款单ID", defaultValue = "1")
    @NotNull(message = "收款单ID不能为空")
    private Long receiveOrderId;

    @Schema(description = "作废原因", defaultValue = "客户退单")
    @NotBlank(message = "作废原因不能为空")
    private String reason;
}
