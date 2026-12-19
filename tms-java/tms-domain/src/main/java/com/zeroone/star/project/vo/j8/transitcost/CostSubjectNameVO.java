package com.zeroone.star.project.vo.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：在途费用-费用科目 名称列表（下拉框用）
 * </p>
 * <p>对应表 t_car_cost_category下拉框只取ID和名称</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author 长梦
 * @version 1.0.0
 */
@Data
@Schema(description = "在途费用科目名称VO")
public class CostSubjectNameVO {

    @Schema(description = "费用科目ID", example = "13",requiredMode = Schema.RequiredMode.REQUIRED)
    private Long categoryId;

    @Schema(description = "费用科目名称", example = "修车费",requiredMode = Schema.RequiredMode.REQUIRED)
    private String categoryName;
}
