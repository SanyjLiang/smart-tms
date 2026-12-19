package com.zeroone.star.project.vo.j5.ap.ypkb;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

@Data
@Schema(description = "付款单金额统计")
public class PayAmountStatisticsVO {
    @Schema(description = "单据数量")
    private Long orderCount;
    @Schema(description = "应付金额合计")
    private BigDecimal payableCashAmount;
    @Schema(description = "已付金额合计")
    private BigDecimal paidAmount;
}
