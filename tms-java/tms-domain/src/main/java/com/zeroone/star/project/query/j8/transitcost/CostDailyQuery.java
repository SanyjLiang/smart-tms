package com.zeroone.star.project.query.j8.transitcost;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;
/**
 * <p>
 * 描述：成本日报查询条件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Featheriwit022
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "成本日报 查询条件")
public class CostDailyQuery extends PageQuery {

    @Schema(description = "日期", type = "string", format = "date", defaultValue = "2026-11-18")
    private String dailyDate;

    @Schema(description = "车牌号", defaultValue = "")
    private String vehicleNumber;
}