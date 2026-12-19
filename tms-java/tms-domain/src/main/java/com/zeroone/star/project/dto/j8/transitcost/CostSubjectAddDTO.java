package com.zeroone.star.project.dto.j8.transitcost;

import com.fasterxml.jackson.annotation.JsonIgnore;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.*;
import lombok.Data;

/**
 * <p>
 * 描述：费用科目 新增入参
 * </p>
 * <p>对应表 t_car_cost_category</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author 长梦
 * @version 1.0.0
 */
@Data
@Schema(description = "费用科目新增DTO")
public class CostSubjectAddDTO {

    @Schema(description = "费用科目名称", example = "修车费", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "分类名称不能为空")
    @Size(max = 100, message = "分类名称长度不能超过100")
    private String categoryName;

    @Schema(description = "费用类型：10-现金，20-油费，30-ETC，40-尿素", example = "10", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "费用类型不能为空")
    private Integer costType;
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "费用类型只能为 10/20/30/40")
    public boolean isCostTypeValid() {
        return costType != null
                && (costType == 10 || costType == 20 || costType == 30 || costType == 40);
    }

    @Schema(description = "支付方式：1-现金，2-油卡，3-ETC卡", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "支付方式不能为空")
    private Integer payMode;
    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "支付方式只能为 1/2/3")
    public boolean isPayModeValid() {
        return payMode != null && payMode >= 1 && payMode <= 3;
    }

    @Schema(description = "排序，数字越小越靠前", example = "8", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "排序不能为空")
    @Min(value = 0, message = "排序不能小于0")
    private Integer sort;
}
