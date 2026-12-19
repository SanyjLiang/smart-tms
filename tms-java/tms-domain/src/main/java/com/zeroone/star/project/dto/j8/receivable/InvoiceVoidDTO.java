package com.zeroone.star.project.dto.j8.receivable;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.util.List;
/**
 * <p>
 * 描述：作废开票申请入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Violet Evergarden
 * @version 1.0.0
 */

@Data
@Schema(description = "作废开票申请入参")
public class InvoiceVoidDTO {

    @Schema(description = "开票信息ID集合", defaultValue = "")
    @NotNull(message = "开票信息ID集合不能为空")
    private List<Long> ids;

    @Schema(description = "作废原因", defaultValue = "")
    @NotNull(message = "作废原因不能为空")
    private String reason;
}
