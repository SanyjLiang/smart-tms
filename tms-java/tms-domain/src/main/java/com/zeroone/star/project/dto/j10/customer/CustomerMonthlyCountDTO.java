package com.zeroone.star.project.dto.j10.customer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/** 某个月的统计数量。 */
@Data
@Schema(description = "客户统计的单月数量")
public class CustomerMonthlyCountDTO {
    @Schema(description = "统计月份，格式为yyyy-MM", example = "2026-01", requiredMode = Schema.RequiredMode.REQUIRED)
    private String month;

    @Schema(description = "该月数量，无数据时为0", example = "12", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long count;
}
