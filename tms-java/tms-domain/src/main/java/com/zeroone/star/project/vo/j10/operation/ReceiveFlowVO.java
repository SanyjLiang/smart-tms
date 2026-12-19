package com.zeroone.star.project.vo.j10.operation;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

@Data
@Schema(description = "应收流水列表项，每行对应一条核销记录")
public class ReceiveFlowVO {

    @Schema(description = "核销日期，对应页面的日期列", example = "2026-11-10")
    private LocalDate verificationTime;

    @Schema(description = "货主简称")
    private String shortName;

    @Schema(description = "本次核销金额，单位为元", example = "400.00")
    private BigDecimal verificationAmount;

    @Schema(description = "流水单号，可为空")
    private String sequenceCode;

    @Schema(description = "收款单号")
    private String receiveOrderNumber;

    @Schema(description = "核销记录备注")
    private String remark;

    @Schema(description = "核销凭证列表，无凭证时为空数组")
    private List<FlowVoucherVO> attachments = List.of();

    @Schema(description = "核销记录创建人姓名")
    private String createUserName;

    @Schema(description = "核销记录创建时间", example = "2026-11-10T10:30:00")
    private LocalDateTime createTime;
}
