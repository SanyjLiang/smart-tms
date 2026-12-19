package com.zeroone.star.project.dto.j9.waybill;

import com.fasterxml.jackson.databind.annotation.JsonDeserialize;
import com.zeroone.star.project.support.j9.waybill.StrictLongDeserializer;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.Digits;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;

/**
 * <p>
 * 修改运单费用-应收明细参数
 * 对应修改费用表单的 receiveCostItemList 项
 * </p>
 *
 * @since 2026-11-22
 */
@Data
@Schema(description = "修改运单费用-应收明细参数")
public class WaybillReceiveCostItemDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 运单应收费用明细ID
     */
    @NotNull(message = "运单应收费用项ID不能为空")
    @Positive(message = "运单应收费用项ID必须大于0")
    @JsonDeserialize(using = StrictLongDeserializer.class)
    @Schema(description = "运单应收费用项ID", example = "3001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long waybillReceiveCostId;

    /**
     * 应收金额，允许为0，最多4位小数
     */
    @NotNull(message = "费用金额不能为空")
    @DecimalMin(value = "0.0000", message = "费用金额不能小于0")
    @Digits(integer = 16, fraction = 4, message = "费用金额最多16位整数和4位小数")
    @Schema(description = "费用金额", example = "12000.0000", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal costAmount;

    /**
     * 备注
     */
    @Size(max = 1000, message = "备注长度不能超过1000")
    @Schema(description = "备注", example = "货主应收运费")
    private String remark;
}
