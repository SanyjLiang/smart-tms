package com.zeroone.star.project.query.j10.operation;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDate;
import java.util.List;

/**
 * 车辆运单统计查询请求Query
 */
@Data
@Schema(description = "车辆运单统计查询请求Query")
public class VehicleWaybillStatisticsPageQuery extends PageQuery {

    @Schema(description = "业务时间-月份开始时间", example = "2026-10-01")
    private LocalDate businessStartDate;

    @Schema(description = "业务时间-月份结束时间", example = "2026-12-01")
    private LocalDate businessEndDate;

    @Schema(description = "车辆ID列表", examples = {"1", "2", "3"})
    private List<Long> vehicleIdList;

    @Schema(description = "经营方式", example = "10")
    private Integer waybillSettleMode;

    @Schema(description = "排除状态", hidden = true)
    private Integer excludeStatus;

    @Schema(description = "企业Id", hidden = true)
    private Long enterpriseId;
}
