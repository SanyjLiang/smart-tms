package com.zeroone.star.project.query.j10.statistics;

import java.time.LocalDate;
import java.util.List;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

/**
 *
 * <p>
 * 描述：排班日统计查询条件
 * </p>
 *
 * @author RecursiveEcho
 * @time 11/18 16:32:43
 */
@Data
@Schema(description = "排班日统计查询条件")
public class ScheduleDayStatisticQuery extends PageQuery {

  @NotNull(message = "开始日期不能为空")
  @DateTimeFormat(pattern = "yyyy-MM-dd")
  @Schema(description = "创建时间-开始日期")
  private LocalDate startDate;

  @NotNull(message = "结束日期不能为空")
  @DateTimeFormat(pattern = "yyyy-MM-dd")
  @Schema(description = "创建时间-结束日期")
  private LocalDate endDate;

  @Schema(description = "部门ID")
  private Long departmentId;

  @Schema(description = "调度员ID列表")
  private List<Long> scheduleIdList;

}
