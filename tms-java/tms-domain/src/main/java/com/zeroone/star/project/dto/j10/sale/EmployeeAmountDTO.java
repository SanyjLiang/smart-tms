package com.zeroone.star.project.dto.j10.sale;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：员工金额汇总
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Data
@Schema(description = "员工金额汇总")
public class EmployeeAmountDTO {

    @Schema(description = "员工ID")
    private Long employeeId;

    @Schema(description = "金额")
    private BigDecimal amount;
}
