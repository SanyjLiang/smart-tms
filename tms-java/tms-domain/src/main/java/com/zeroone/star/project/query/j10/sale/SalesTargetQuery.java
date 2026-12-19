package com.zeroone.star.project.query.j10.sale;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * 销售目标查询条件。
 *
 * @author j10组
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "销售目标分页查询条件，企业范围由登录上下文确定")
public class SalesTargetQuery extends PageQuery {
    @NotNull(message = "年份不能为空")
    @Min(value = 2021, message = "年份不能小于2021")
    @Max(value = 2099, message = "年份不能大于2099")
    @Schema(description = "查询年份", example = "2026", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer year;

    @Schema(description = "销售人员ID，不传则查询当前企业销售人员", example = "15")
    private Long employeeId;

    public SalesTargetQuery() {
        setPageIndex(1);
        setPageSize(10);
    }
}
