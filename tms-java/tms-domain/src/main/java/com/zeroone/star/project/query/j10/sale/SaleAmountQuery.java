package com.zeroone.star.project.query.j10.sale;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;

/**
 * <p>
 * 描述：销售收入成本明细表查询条件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Data
@Schema(description = "销售收入成本明细表查询条件")
public class SaleAmountQuery extends PageQuery {

    @NotNull(message = "请选择月份")
    @JsonFormat(pattern = "yyyy-MM-dd")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    @Schema(description = "业务月份，取该月任意一天即可", example = "2026-11-01", requiredMode = Schema.RequiredMode.REQUIRED)
    private LocalDate queryDate;

    @Schema(description = "业务负责人ID，可选")
    private Long employeeId;

    @Schema(description = "部门ID，可选")
    private Long departmentId;

    @Schema(description = "企业ID，可选，不传则查询全部企业")
    private Long enterpriseId;
}
