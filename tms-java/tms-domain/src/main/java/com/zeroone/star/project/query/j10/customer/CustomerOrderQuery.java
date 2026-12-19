package com.zeroone.star.project.query.j10.customer;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Min;
import lombok.Data;
import lombok.EqualsAndHashCode;

/** 客户下单分页查询条件；导出使用不含分页的 CustomerOrderFilterQuery。 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "客户下单统计分页查询条件")
public class CustomerOrderQuery extends CustomerOrderFilterQuery {
    @Min(value = 1, message = "页码最小值为1")
    @Schema(description = "查询页码，从1开始", example = "1", defaultValue = "1")
    private long pageIndex = 1;

    @Min(value = 1, message = "每页条数最小值为1")
    @Schema(description = "每页条数", example = "10", defaultValue = "10")
    private long pageSize = 10;
}
