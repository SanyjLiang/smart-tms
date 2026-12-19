package com.zeroone.star.project.vo.j10.customer_service.cost;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：客服成本VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j10组
 * @version 1.0.0
 */
@Schema(description = "客服成本VO")
@Data
public class CustomerServiceCostVO {

    @Schema(description = "员工姓名", example = "张三", requiredMode = Schema.RequiredMode.REQUIRED)
    private String employeeName;

    @Schema(description = "收款金额", example = "10000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal receiveAmount;

    @Schema(description = "应付金额", example = "6000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal payableAmount;

    @Schema(description = "工资", example = "3000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal salaryAmount;

    @Schema(description = "车费", example = "500.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal carCostAmount;

    @Schema(description = "税费", example = "300.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal taxAmount;

    @Schema(description = "费用支出", example = "3800.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal expenseAmount;

    @Schema(description = "利润", example = "2000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal profitAmount;

    @Schema(description = "利润率 单位: ％", example = "25", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal profitRate;
}
