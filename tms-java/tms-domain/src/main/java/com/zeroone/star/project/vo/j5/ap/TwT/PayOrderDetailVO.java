package com.zeroone.star.project.vo.j5.ap.TwT;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;

@Data
@Schema(description = "付款单详细信息VO")
public class PayOrderDetailVO {

    @Schema(description = "付款单id")
    private Long payOrderId;

    @Schema(description = "付款单号")
    private String payOrderNumber;

    @Schema(description = "运单id")
    private Long waybillId;

    @Schema(description = "订单id")
    private Long orderId;

    @Schema(description = "单据类型 1普通 2网络 3安联")
    private Integer orderType;

    @Schema(description = "付款单类型")
    private Integer payOrderType;

    @Schema(description = "企业id")
    private Long enterpriseId;

    @Schema(description = "货主id")
    private Long shipperId;

    @Schema(description = "司机id")
    private Long driverId;

    @Schema(description = "车辆id")
    private Long vehicleId;

    @Schema(description = "车队id")
    private Long fleetId;

    @Schema(description = "油卡id")
    private Long oilCardId;

    @Schema(description = "应付总金额")
    private BigDecimal payableTotalAmount;

    @Schema(description = "已支付总金额")
    private BigDecimal paidTotalAmount;

    @Schema(description = "凭证附件")
    private String attachment;

    @Schema(description = "交易流水号")
    private String sequenceCode;

    @Schema(description = "付款时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime payTime;

    @Schema(description = "审核状态(1待审核 2审核中 3通过 4驳回 5抄送 9撤销)")
    private Integer auditStatus;

    @Schema(description = "审批流id，调用「企业办公-审批列表」接口查询审批记录时使用")
    private Long flowInstanceId;

    @Schema(description = "付款单状态")
    private Integer payOrderStatus;

    @Schema(description = "是否核销")
    private Integer verificationFlag;

    @Schema(description = "备注")
    private String remark;

    @Schema(description = "创建人id")
    private Long createUserId;

    @Schema(description = "创建人名称")
    private String createUserName;

    @Schema(description = "创建时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime createTime;

    @Schema(description = "更新时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private LocalDateTime updateTime;

    @Schema(description = "付款信息")
    private PaymentVO payment;

    @Schema(description = "收款信息")
    private ReceiveVO receive;

    @Schema(description = "费用项列表")
    private List<CostItemVO> costItems;

    @Data
    @Schema(description = "付款信息")
    public static class PaymentVO {
        @Schema(description = "付款银行")
        private String payBankName;
        @Schema(description = "付款账户名")
        private String payAccountName;
        @Schema(description = "付款银行账号")
        private String payBankAccount;
    }

    @Data
    @Schema(description = "收款信息")
    public static class ReceiveVO {
        @Schema(description = "收款银行类型")
        private String receiveBankType;
        @Schema(description = "收款银行")
        private String receiveBankName;
        @Schema(description = "收款支行")
        private String receiveBankBranchName;
        @Schema(description = "收款账户名")
        private String receiveAccountName;
        @Schema(description = "收款银行账号")
        private String receiveBankAccount;
    }

    @Data
    @Schema(description = "费用项")
    public static class CostItemVO {
        @Schema(description = "费用项id")
        private Long costItemId;
        @Schema(description = "费用项名称")
        private String costItemName;
        @Schema(description = "费用金额")
        private BigDecimal costAmount;
        @Schema(description = "备注")
        private String remark;
    }
}
