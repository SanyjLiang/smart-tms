package com.zeroone.star.project.dto.j5.ap.ayou;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

@Data
@Schema(description = "作废应付DTO")
public class CancelPayDTO {
    @Schema(description = "付款单ID", example = "10001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "付款单ID不能为空")
    private Long payOrderId;

    @Schema(description = "作废备注（作废原因）", example = "重复申请，作废处理", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String remark;
}
