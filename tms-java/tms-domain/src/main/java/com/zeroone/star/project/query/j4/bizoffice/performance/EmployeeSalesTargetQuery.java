package com.zeroone.star.project.query.j4.bizoffice.performance;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述: 业绩目标列表查询类
 * </p>
 * <p>版权: &copy;01星球</p>
 * <p>地址: 01星球总部</p>
 * @author xiaojun
 * @version 1.0.0
 */
@Schema(description = "业绩目标列表查询类")
@Data
@EqualsAndHashCode(callSuper = true)
public class EmployeeSalesTargetQuery extends PageQuery {

    @Schema(description = "员工姓名（模糊匹配）", example = "张")
    private String keyword;

    @Schema(description = "年份", example = "2026", type = "integer", format = "int32")
    @Min(value = 2000, message = "年份不合法")
    @Max(value = 2100, message = "年份不合法")
    private Integer year;

    @Schema(description = "月份", example = "10", type = "integer", format = "int32")
    @Min(value = 1, message = "月份不合法")
    @Max(value = 12, message = "月份不合法")
    private Integer month;
}