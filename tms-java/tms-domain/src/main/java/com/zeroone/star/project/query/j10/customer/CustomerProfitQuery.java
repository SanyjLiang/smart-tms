package com.zeroone.star.project.query.j10.customer;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：客户毛利分页查询条件（筛选条件 + 分页）
 * </p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j10组-Eye
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "客户毛利分页查询条件")
public class CustomerProfitQuery extends CustomerProfitFilterQuery {

    @Min(value = 1, message = "页码最小值为1")
    @Schema(description = "查询页码，从1开始", example = "1", defaultValue = "1")
    private Long pageIndex = 1L;

    @Min(value = 1, message = "每页条数最小值为1")
    @Max(value = 500, message = "每页条数最大值为500")
    @Schema(description = "每页条数，最大500", example = "15", defaultValue = "15")
    private Long pageSize = 15L;
}
