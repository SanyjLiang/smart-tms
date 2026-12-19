package com.zeroone.star.project.dto.j9.order;

import com.zeroone.star.project.support.j9.order.IntegerValues;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.DecimalMin;
import jakarta.validation.constraints.Digits;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import java.math.BigDecimal;
import lombok.Data;

/**
 * 新增订单货物信息。
 *
 * @author j9
 */
@Data
@Schema(description = "新增订单货物信息")
public class OrderGoodsDTO {

    /** 货物类型字典编码。 */
    @Schema(description = "货物类型字典编码", example = "0100", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "货物类型不能为空")
    @Size(max = 100)
    private String goodsType;

    /** 货物名称。 */
    @Schema(description = "货物名称", example = "木材", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "货物名称不能为空")
    @Size(max = 100)
    private String goodsName;

    /** 货物量，最多三位小数。 */
    @Schema(description = "货物量，最多三位小数", example = "20.000", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "货物量不能为空")
    @DecimalMin("0.001")
    @Digits(integer = 8, fraction = 3)
    private BigDecimal goodsQuantity;

    /** 货物单位：10-车，20-箱，30-件，40-吨。 */
    @Schema(description = "货物单位：10-车，20-箱，30-件，40-吨", example = "40", type = "integer", allowableValues = {"10", "20", "30", "40"}, requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "货物单位不能为空")
    @IntegerValues(value = {10, 20, 30, 40}, message = "goodsUnit取值不合法")
    private Integer goodsUnit;

    /** 货物备注。 */
    @Schema(description = "货物备注", example = "轻拿轻放")
    @Size(max = 1000)
    private String remark;
}
