package com.zeroone.star.project.vo.j10.customer;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.math.BigDecimal;
import java.time.LocalDate;

/**
 * 代收款订单VO
 */
@Data
@Schema(description = "待收款订单VO")
public class WaitReceiveOrderAmountVO {

    @Schema(description = "收款单号", example = "SK202603280003")
    private String receiveOrderNumber;

    @Schema(description = "货主名称", example = "李四")
    private String consignor;

    @Schema(description = "负责人名字", example = "张三")
    private String managerName;

    @Schema(description = "逾期天数", example = "2")
    private Integer overdueDays;

    @Schema(description = "应收合计", example = "1200.00")
    private BigDecimal totalAmount;

    @Schema(description = "已销金额", example = "200.00")
    private BigDecimal verificationAmount;

    @Schema(description = "未销金额", example = "1000.00")
    private BigDecimal waitReceiveAmount;

    @Schema(description = "账期", example = "2026-10-01")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private LocalDate accountPeriodDate;
}
