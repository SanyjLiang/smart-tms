package com.zeroone.star.project.query.j8.receivable;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "申请开票 查询条件")
public class InvoiceQuery extends PageQuery {

    @Schema(description = "收款单号（模糊查询）", defaultValue = "")
    private String receiveOrderNumber;

    @Schema(description = "货主（模糊匹配货主简称 short_name 或货主名称 consignor）", defaultValue = "")
    private String consignor;

    @Schema(description = "是否需要开票：0-不需要，1-需要", defaultValue = "")
    private Integer makeInvoiceFlag;

    @Schema(description = "开票状态", defaultValue = "")
    private Integer invoiceStatus;

    @Schema(description = "开票开始时间", type = "string", format = "date-time", defaultValue = "2026-01-01 00:00:00")
    private String startTime;

    @Schema(description = "开票结束时间", type = "string", format = "date-time", defaultValue = "2026-12-31 23:59:59")
    private String endTime;
}
