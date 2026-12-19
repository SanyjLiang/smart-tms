package com.zeroone.star.project.vo.j10.operation;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

@Data
@Schema(description = "资金流水汇总金额")
public class CapitalFlowSummaryVO {

    @Schema(description = "应收已核销金额合计，单位为元", example = "1500.00")
    private BigDecimal receiveAmount;

    @Schema(description = "应付已核销金额合计，单位为元", example = "1000.00")
    private BigDecimal payAmount;
}
