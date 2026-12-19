package com.zeroone.star.project.vo.j10.sale;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import java.math.BigDecimal;

/**
 * 销售目标月份返回数据。
 *
 * @author j10组
 */
@Data
@Schema(description = "员工某月销售目标")
public class SalesTargetMonthVO {
    @Schema(description = "年份", example = "2026")
    private Integer year;
    @Schema(description = "月份，1至12", example = "1")
    private Integer month;
    @Schema(description = "目标金额，单位元", example = "50000.00")
    private BigDecimal target;
    @Schema(description = "备注", example = "1月销售目标")
    private String remark;
}
