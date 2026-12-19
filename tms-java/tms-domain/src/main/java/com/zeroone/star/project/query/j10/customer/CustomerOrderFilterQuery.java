package com.zeroone.star.project.query.j10.customer;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Pattern;
import lombok.Data;

/** 客户下单查询和导出共用的筛选条件。 */
@Data
@Schema(description = "客户下单统计筛选条件")
public class CustomerOrderFilterQuery {
    @Schema(description = "客户名称关键字，匹配简称或全称", example = "星球物流")
    private String keywords;    // 客户名称关键字

    @NotNull(message = "统计年份不能为空")
    @Min(value = 1, message = "统计年份不能小于1")
    @Max(value = 9999, message = "统计年份不能大于9999")
    @Schema(description = "统计年份", example = "2026", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer year;   // 统计年份

    @NotNull(message = "统计类型不能为空")
    @Pattern(regexp = "ORDER|WAYBILL", message = "统计类型只能是ORDER或WAYBILL")
    @Schema(description = "统计类型：ORDER订单量（按创建时间），WAYBILL运单量（按装货时间）；默认WAYBILL",
            allowableValues = {"ORDER", "WAYBILL"}, defaultValue = "WAYBILL", example = "WAYBILL")
    private String statisticType = "WAYBILL";   // 统计类型
}
