package com.zeroone.star.project.query.j8.transitcost;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：费用科目 查询条件
 * </p>
 * <p>对应表 t_car_cost_category</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author 长梦
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "费用科目查询类")
public class CostSubjectQuery extends PageQuery {

    @Schema(description = "费用科目名称（模糊查询）",example="修车费")
    private String categoryName;

    @Schema(description = "费用类型(10-现金，20-油费，30-ETC，40-尿素,-1-全部)", defaultValue = "-1")
    private Integer costType=-1;

    @Schema(description = "支付方式(1-现金，2-油卡，3-ETC卡,-1-全部)", defaultValue = "-1")
    private Integer payMode=-1;
}
