package com.zeroone.star.project.query.j10.sale;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;
import java.util.List;

/**
 * <p>
 * 描述：销售日报表查询条件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Data
@Schema(description = "销售日报表查询条件")
public class SaleDayStatisticQuery extends PageQuery {

    @NotNull(message = "创建时间开始不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @Schema(description = "创建时间开始（含），以yyyy-MM-dd传入", example = "2026-11-01", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDate startDate;

    @NotNull(message = "创建时间结束不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @Schema(description = "创建时间结束（含当天），以yyyy-MM-dd传入", example = "2026-11-30", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDate endDate;

    @Schema(description = "销售ID列表")
    private List<Long> salesIdList;

    @Schema(description = "部门ID，可选")
    private Long departmentId;

    @Schema(description = "企业ID，可选，不传则查询全部企业")
    private Long enterpriseId;
}
