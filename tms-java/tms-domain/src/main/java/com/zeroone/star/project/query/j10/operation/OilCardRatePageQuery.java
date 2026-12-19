package com.zeroone.star.project.query.j10.operation;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDate;
import java.util.Collection;

/**
 * 外调车油卡比例查询请求Query
 */
@Data
@Schema(description = "外调车油卡比例查询请求Query")
public class OilCardRatePageQuery extends PageQuery {

    @Schema(description = "月份", example = "2026-11-18")
    private LocalDate queryDate;

    @Schema(description = "员工id|可选", example = "2")
    private Long employeeId;

    @Schema(description = "结算类型", hidden = true)
    private Integer settleMode;

    @Schema(description = "员工ID列表", hidden = true)
    private Collection<Long> employeeIdList;

    @Schema(description = "排除运单状态类型", hidden = true)
    private Integer excludeStatus;

    @Schema(description = "企业Id", hidden = true)
    private Long enterpriseId;
}
