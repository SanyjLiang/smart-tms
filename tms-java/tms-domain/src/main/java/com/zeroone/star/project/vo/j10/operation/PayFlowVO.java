package com.zeroone.star.project.vo.j10.operation;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;

@Data
@Schema(description = "应付流水列表项，每行对应一张付款单")
public class PayFlowVO {

    @Schema(description = "付款时间，对应页面的日期列，可为空", example = "2026-11-10T10:30:00")
    private LocalDateTime payTime;

    @Schema(description = "付款单已支付金额，单位为元", example = "1000.00")
    private BigDecimal payAmount;

    @Schema(description = "流水单号，可为空")
    private String sequenceCode;

    @Schema(description = "付款单号")
    private String payOrderNumber;

    @Schema(description = "付款单备注")
    private String remark;

    @Schema(description = "付款凭证列表，无凭证时为空数组")
    private List<FlowVoucherVO> attachments = List.of();

    @Schema(description = "付款单创建人姓名")
    private String createUserName;

    @Schema(description = "付款单创建时间", example = "2026-11-09T15:00:00")
    private LocalDateTime createTime;
}
