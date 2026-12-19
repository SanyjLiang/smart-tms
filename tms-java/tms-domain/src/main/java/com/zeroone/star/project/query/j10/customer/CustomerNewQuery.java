package com.zeroone.star.project.query.j10.customer;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import java.util.List;

/** 客户新增月统计查询条件。 */
@Data
@Schema(description = "客户新增月统计查询条件")
public class CustomerNewQuery {
    @NotNull(message = "统计年份不能为空")
    @Min(value = 1, message = "统计年份不能小于1")
    @Max(value = 9999, message = "统计年份不能大于9999")
    @Schema(description = "统计年份", example = "2026", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer year;   // 统计年份

    @Schema(description = "销售负责人ID列表，不传或为空时不按销售筛选")
    private List<String> managerIdList; // 销售负责人

    @Schema(description = "企业ID，由登录上下文获取", hidden = true)
    private String enterpriseId; // 企业 ID
}
