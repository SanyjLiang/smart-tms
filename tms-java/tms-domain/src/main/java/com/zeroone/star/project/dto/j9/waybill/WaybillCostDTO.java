package com.zeroone.star.project.dto.j9.waybill;

import com.fasterxml.jackson.databind.annotation.JsonDeserialize;
import com.zeroone.star.project.support.j9.waybill.StrictLongDeserializer;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;

import java.io.Serializable;
import java.util.List;

/**
 * <p>
 * 修改运单费用参数
 * 对应修改费用表单的应收、应付明细
 * </p>
 *
 * @since 2026-11-22
 */
@Data
@Schema(description = "修改运单费用参数")
public class WaybillCostDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 运单ID
     */
    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @JsonDeserialize(using = StrictLongDeserializer.class)
    @Schema(description = "运单ID", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillId;

    /**
     * 应付费用明细列表
     */
    @NotEmpty(message = "应付费用项不能为空")
    @Valid
    @Schema(description = "应付费用明细列表", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<@NotNull(message = "应付费用项不能为null") WaybillCostItemDTO> costItemList;

    /**
     * 应收费用明细列表
     */
    @NotEmpty(message = "应收费用项不能为空")
    @Valid
    @Schema(description = "应收费用明细列表", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<@NotNull(message = "应收费用项不能为null") WaybillReceiveCostItemDTO> receiveCostItemList;
}
