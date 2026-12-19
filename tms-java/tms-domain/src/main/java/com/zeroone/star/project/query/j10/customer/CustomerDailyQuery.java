package com.zeroone.star.project.query.j10.customer;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.time.LocalDate;
import java.util.List;

/**
 * 客户日报查询参数
 */
@Data
@EqualsAndHashCode(callSuper = true)
public class CustomerDailyQuery extends PageQuery {

    @Schema(description = "货主id", example = "1")
    private String shipperId;

    @Schema(description = "销售id集合", example = "2,3,4")
    private List<Long> managerIdList;

    @Schema(description = "开始日期", example = "2026-10-01", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDate startDate;

    @Schema(description = "结束日期", example = "2026-12-10", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDate endDate;

    @Schema(description = "排除的运单状态", hidden = true)
    private Integer excludeStatus;

    @Schema(description = "订单状态", hidden = true)
    private Integer orderStatus;

    @Schema(description = "企业id", hidden = true)
    private Long enterpriseId;

    @Schema(description = "是否核销", hidden = true)
    private Boolean verificationFlag;

    @Schema(description = "业务人类型", hidden = true)
    private Integer type;

    @Schema(description = "账期", hidden = true)
    private LocalDate accountPeriodDate;
}