package com.zeroone.star.project.vo.j10.sale;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import java.math.BigDecimal;

/**
 * 销售应收统计返回数据。
 *
 * @author j10组
 */
@Data
@Schema(description = "销售应收统计行，按销售人员汇总")
public class SalesReceiveVO {
    @Schema(description = "员工姓名", example = "张三")
    private String employeeName;
    @Schema(description = "应收金额，单位元", example = "125000.0000")
    private BigDecimal receiveAmount;
    @Schema(description = "应收占比，百分数数值，25表示25%；分母为当前筛选下全部员工应收合计，不是本页合计", example = "25.00")
    private BigDecimal receiveAmountRate;
}
