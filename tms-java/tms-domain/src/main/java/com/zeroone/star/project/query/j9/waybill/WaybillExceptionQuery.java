package com.zeroone.star.project.query.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;
/**
 * @author L
 *
 */
@Data
@Schema(description = "运单异常查询条件")
public class WaybillExceptionQuery {

    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @Schema(description = "运单ID", example = "15", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;
}
