package com.zeroone.star.project.query.j10.operation;

import com.fasterxml.jackson.annotation.JsonIgnore;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.AssertTrue;
import lombok.Getter;
import lombok.Setter;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

@Getter
@Setter
@Schema(description = "应收和应付资金流水的分页查询条件")
public class CapitalFlowPageQuery extends PageQuery {

    @Schema(description = "业务开始日期（含当日）。应收按核销日期，应付按付款日期",
            example = "2026-11-01")
    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    private LocalDate businessStartDate;

    @Schema(description = "业务结束日期（含当日）。应收按核销日期，应付按付款日期",
            example = "2026-11-30")
    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    private LocalDate businessEndDate;

    @Schema(description = "记录创建的开始日期（含当日）", example = "2026-11-01")
    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    private LocalDate createStartDate;

    @Schema(description = "记录创建的结束日期（含当日）", example = "2026-11-30")
    @DateTimeFormat(iso = DateTimeFormat.ISO.DATE)
    private LocalDate createEndDate;

    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "业务开始日期不能晚于业务结束日期")
    public boolean isBusinessDateRangeValid() {
        return businessStartDate == null || businessEndDate == null
                || !businessStartDate.isAfter(businessEndDate);
    }

    @JsonIgnore
    @Schema(hidden = true)
    @AssertTrue(message = "创建开始日期不能晚于创建结束日期")
    public boolean isCreateDateRangeValid() {
        return createStartDate == null || createEndDate == null
                || !createStartDate.isAfter(createEndDate);
    }
}
