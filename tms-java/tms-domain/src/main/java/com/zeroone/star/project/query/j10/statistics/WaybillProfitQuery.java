package com.zeroone.star.project.query.j10.statistics;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.List;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

/**
 * 运单利润查询与导出筛选条件。
 *
 * <p>为防止全表扫描，创建起止日期或业务起止月份至少填一组，且单次查询跨度不超过 1 个月。
 *
 * @author RecursiveEcho
 * @time 11/18 19:02:43
 */
@Data
@Schema (description = "运单利润查询条件")
public class WaybillProfitQuery extends PageQuery {


  @Schema(description = "关键字：运单号/订单号/货主名称/货主简称")
  private String keywords;

  @Schema(description = "司机ID")
  private Long driverId;

  @Schema(description = "车辆ID列表")
  private List<Long> vehicleIdList;

  @Schema(description = "销售员ID列表")
  private List<Long> managerIdList;

  @Schema(description = "调度员ID列表")
  private List<Long> scheduleIdList;

  @Schema(description = "客服ID列表")
  private List<Long> customerIdList;

  @Schema(description = "运输方式")
  private Integer transportMode;

  @NotNull(message = "运单创建开始日期不能为空")
  @Schema(description = "运单创建开始日期")
  @DateTimeFormat(pattern = "yyyy-MM-dd")
  private LocalDate startTime;

  @NotNull(message = "运单创建结束日期不能为空")
  @Schema(description = "运单创建结束日期")
  @DateTimeFormat(pattern = "yyyy-MM-dd")
  private LocalDate endTime;

  @NotNull(message = "业务开始月份不能为空")
  @Schema(description = "业务开始月份，传该月第一天", example = "2026-11-01")
  @DateTimeFormat(pattern = "yyyy-MM-dd")
  private LocalDate businessStartDate;

  @NotNull(message = "业务结束月份不能为空")
  @Schema(description = "业务结束月份，传该月第一天", example = "2026-11-01")
  @DateTimeFormat(pattern = "yyyy-MM-dd")
  private LocalDate businessEndDate;

  @Schema(description = "装货开始日期")
  @DateTimeFormat(pattern = "yyyy-MM-dd")
  private LocalDate startLoadTime;

  @Schema(description = "装货结束日期")
  @DateTimeFormat(pattern = "yyyy-MM-dd")
  private LocalDate endLoadTime;

  @Schema(description = "卸货开始日期")
  @DateTimeFormat(pattern = "yyyy-MM-dd")
  private LocalDate startUnloadTime;

  @Schema(description = "卸货结束日期")
  @DateTimeFormat(pattern = "yyyy-MM-dd")
  private LocalDate endUnloadTime;

  @Schema(description = "利润区间开始金额")
  private BigDecimal startProfitAmount;

  @Schema(description = "利润区间结束金额")
  private BigDecimal endProfitAmount;
}

