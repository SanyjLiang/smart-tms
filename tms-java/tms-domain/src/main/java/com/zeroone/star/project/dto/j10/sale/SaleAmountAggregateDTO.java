package com.zeroone.star.project.dto.j10.sale;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：销售收入成本汇总
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Data
@Schema(description = "销售收入成本汇总")
public class SaleAmountAggregateDTO {

    @Schema(description = "员工ID")
    private Long employeeId;

    @Schema(description = "业务应收")
    private BigDecimal receiveAmount;

    @Schema(description = "业务应付")
    private BigDecimal payableAmount;

    @Schema(description = "费用支出")
    private BigDecimal expenseAmount;

    @Schema(description = "司机工资")
    private BigDecimal salaryAmount;

    @Schema(description = "在途费用")
    private BigDecimal carCostAmount;

    @Schema(description = "税金")
    private BigDecimal taxAmount;
}
