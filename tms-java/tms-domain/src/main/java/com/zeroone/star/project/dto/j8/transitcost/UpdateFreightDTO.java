package com.zeroone.star.project.dto.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.PositiveOrZero;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：费用日报-编辑运费入参
 * </p>
 * <p>用于修改运单的应收运费（t_waybill.receive_amount）。</p>
 * <p>业务规则：已提交核算（submit_receive_flag=1）的运单不允许修改运费，需先撤销提交。</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@Schema(description = "编辑运费入参")
public class UpdateFreightDTO {

    @Schema(description = "运单ID", example = "9001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "运单不能为空")
    private Long waybillId;

    @Schema(description = "应收运费（元），不允许为负", example = "10000.00", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "运费不能为空")
    @PositiveOrZero(message = "运费不能为负数")
    private BigDecimal receiveAmount;
}
