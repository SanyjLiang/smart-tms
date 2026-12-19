package com.zeroone.star.project.vo.j10.customer;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;

/**
 * 客户日报返回数据
 */
@Data
public class CustomerDailyVO {

    @Schema(description = "货主ID", example = "1001")
    private Long shipperId;

    @Schema(description = "货主名称", example = "上海某某物流有限公司")
    private String consignor;

    @Schema(description = "运单数量", example = "12")
    private Integer waybillCount;

    @Schema(description = "异常运单数量", example = "0")
    private Integer cancelOrderCount;

    @Schema(description = "应收金额", example = "12500.00")
    private BigDecimal receiveAmount;

    @Schema(description = "运费金额", example = "9800.00")
    private BigDecimal freightAmount;

    @Schema(description = "异常金额", example = "0.00")
    private BigDecimal exceptionAmount;

    @Schema(description = "司机工资", example = "1500.00")
    private BigDecimal salaryAmount;

    @Schema(description = "在途费用", example = "320.50")
    private BigDecimal carCostAmount;

    @Schema(description = "税率", example = "0.09")
    private BigDecimal taxRate;

    @Schema(description = "利润", example = "880.50")
    private BigDecimal profitAmount;

    @Schema(description = "去年同期运单数量", example = "10")
    private Integer lastYearWaybillCount;

    @Schema(description = "去年同期下单金额", example = "11000.00")
    private BigDecimal lastYearWaybillReceiveAmount;

    @Schema(description = "比例", example = "12")
    private BigDecimal rate;

    @Schema(description = "应收账款金额", example = "12500.00")
    private BigDecimal receiveCostAmount;

    @Schema(description = "已开票金额", example = "10000.00")
    private BigDecimal invoiceAmount;

    @Schema(description = "未开票金额", example = "2500.00")
    private BigDecimal waitInvoiceAmount;

    @Schema(description = "未回收金额", example = "2500.00")
    private BigDecimal unRecoveredAmount;

//    @Schema(description = "所属公司ID", example = "1")
//    private Long enterpriseId;
//
//    @Schema(description = "所属公司", example = "上海某某物流有限公司")
//    private String enterpriseName;

    @Schema(description = "业务负责人ID", example = "100")
    private Long managerId;

    @Schema(description = "业务负责人", example = "张三")
    private String managerName;

}