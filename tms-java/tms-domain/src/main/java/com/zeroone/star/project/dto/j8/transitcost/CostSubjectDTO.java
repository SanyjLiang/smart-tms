package com.zeroone.star.project.dto.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：费用科目 修改入参
 * </p>
 * <p>对应表 t_car_cost_category</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author 长梦
 * @version 1.0.0
 */
@Data
@Schema(description = "费用科目 修改DTO")
public class CostSubjectDTO extends CostSubjectAddDTO{

    @Schema(description = "费用科目ID：修改必传", example = "13", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "分类ID不能为空")
    private Long categoryId;


}
