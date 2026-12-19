package com.zeroone.star.project.vo.j10.statistics;

import io.swagger.v3.oas.annotations.media.Schema;

import java.math.BigDecimal;

import lombok.Data;

/**
 *
 *<p>
 * 描述：排班日统计查询结果
 * <p>
 *
 * @author RecursiveEcho
 * @time 11/18 16:54:10
 */
@Data
@Schema (description = "排班日统计查询结果")
public class ScheduleDayStatisticVO {

  @Schema (description = "员工ID")
  private Long employeeId;

  @Schema (description = "所属部门ID")
  private Long departmentId;

  @Schema (description = "员工姓名")
  private String employeeName;

  @Schema (description = "所属部门")
  private String departmentName;

  @Schema (description = "业务所属企业")
  private String enterpriseName;

  @Schema (description = "运单量")
  private Integer waybillCount;

  @Schema(description = "异常数量")
  private Integer inCompleteOrderCount;

  @Schema(description = "去年同期派车量")
  private Integer lastYearWaybillCount;

  @Schema(description = "应付金额")
  private BigDecimal payableAmount;

  @Schema(description = "派车金额")
  private BigDecimal freightAmount;

  @Schema (description = "油卡金额")
  private BigDecimal oilCardAmount;

  @Schema (description = "油卡占比")
  private BigDecimal oilCardRate;

  @Schema(description = "去年同期运单金额")
  private BigDecimal lastYearFreightAmount;

  @Schema (description = "比例")
  private BigDecimal rate;

}
