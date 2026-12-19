package com.zeroone.star.project.dto.j10.sale;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：销售日报表运单及费用汇总
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Data
@Schema(description = "销售日报表运单及费用汇总")
public class SaleDayAggregateDTO {

    @Schema(description = "员工ID")
    private Long employeeId;

    @Schema(description = "运单量")
    private Integer waybillCount;

    @Schema(description = "应收金额")
    private BigDecimal receiveAmount;

    @Schema(description = "运费金额")
    private BigDecimal freightAmount;

    @Schema(description = "油卡金额")
    private BigDecimal oilCardAmount;

    @Schema(description = "异常金额")
    private BigDecimal exceptionAmount;

    @Schema(description = "司机工资")
    private BigDecimal salaryAmount;

    @Schema(description = "在途费用")
    private BigDecimal carCostAmount;

    @Schema(description = "税后毛利额")
    private BigDecimal profitAmount;
}
