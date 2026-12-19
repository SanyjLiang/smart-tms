package com.zeroone.star.project.query.j8.transitcost;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：费用周报表查询条件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j8
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "费用周报表查询条件")
public class WeeklyCostQuery extends PageQuery {

    @Schema(description = "车辆ID，不传时统计所有自有车", example = "1001", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Long vehicleId;

    @Schema(description = "周度开始日期", type = "string", format = "date", example = "2026-11-16", requiredMode = Schema.RequiredMode.REQUIRED)
    private String startDate;

    @Schema(description = "周度结束日期", type = "string", format = "date", example = "2026-11-22", requiredMode = Schema.RequiredMode.REQUIRED)
    private String endDate;
}
