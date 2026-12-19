package com.zeroone.star.project.query.j10.customer_service;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;
import java.util.List;

/**
 * 客服运单数量分页查询Query
 */
@Data
@Schema(description = "客服运单数量分页查询Query")
public class CustomerWaybillCountPageQuery extends PageQuery {

    @Schema(description = "客服ID")
    private List<Long> employeeIdList;

    @Schema(description = "运输模式")
    private List<Integer> tripTypeList;

    @Schema(description = "业务时间", example = "2026-10-01", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @NotNull
    private LocalDate time;

    @Schema(description = "排除的订单状态", hidden = true)
    private Integer excludeOrderStatus;

    @Schema(description = "排除运单的状态", hidden = true)
    private Integer excludeWaybillStatus;

    @Schema(description = "企业Id", hidden = true)
    private Long enterpriseId;
}
