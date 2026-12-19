package com.zeroone.star.project.vo.j8.receivable;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * <p>
 * 描述：核销金额统计
 * </p>
 * <p>按 t_receive_order + t_receive_order_verification 聚合计算</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@Schema(description = "核销金额统计")
public class TotalVerificationVO {

    @Schema(description = "应收总额", example = "8800.0000")
    private BigDecimal totalReceivables;

    @Schema(description = "已核销金额", example = "1.0000")
    private BigDecimal writtenOffAmount;

    @Schema(description = "未核销金额", example = "8799.0000")
    private BigDecimal unwrittenOffAmount;

    @Schema(description = "逾期金额", example = "0.0000")
    private BigDecimal overdueAmount;
}
