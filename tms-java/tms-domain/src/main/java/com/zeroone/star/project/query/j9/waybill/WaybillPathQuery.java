package com.zeroone.star.project.query.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;

/**
 * <p>
 * 运单路线信息查询参数
 * </p>
 *
 * @author mie
 * @since 2026-11-21
 */
@Data
@Schema(description = "运单路线信息查询参数")
public class WaybillPathQuery {

    /**
     * 运单ID
     */
    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @Schema(description = "运单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;
}
