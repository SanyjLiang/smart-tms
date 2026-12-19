package com.zeroone.star.project.vo.j10.statistics;

import java.math.BigDecimal;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 运单利润应收费用明细项（仅保留金额大于 0 的费用项）。
 *
 * @author RecursiveEcho
 * @time 11/22 15:52:59
 */
@Data
@Schema(description = "运单利润应收费用明细")
public class WaybillProfitReceiveCostVO {

  @Schema(description = "费用项ID")
  private Long costItemId;

  @Schema(description = "费用金额")
  private BigDecimal costAmount;
}
