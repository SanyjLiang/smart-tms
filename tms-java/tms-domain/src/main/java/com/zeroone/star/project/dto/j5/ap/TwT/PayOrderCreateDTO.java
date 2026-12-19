package com.zeroone.star.project.dto.j5.ap.TwT;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.util.List;

@Data
@Schema(description = "新增付款单请求参数")
public class PayOrderCreateDTO {

    @Schema(description = "运单id", example = "1001")
    private Long waybillId;

    @Schema(description = "货主id", example = "2001")
    private Long shipperId;

    @Schema(description = "司机id", example = "3001")
    private Long driverId;

    @Schema(description = "车辆id", example = "4001")
    private Long vehicleId;

    @Schema(description = "车队id", example = "5001")
    private Long fleetId;

    @Schema(description = "付款单类型", example = "1")
    private Integer payOrderType;

    @Schema(description = "应付总金额", example = "9000.00")
    private BigDecimal payableTotalAmount;

    @Schema(description = "凭证附件")
    private String attachment;

    @Schema(description = "备注")
    private String remark;

    @Schema(description = "付款信息")
    private PaymentDTO payment;

    @Schema(description = "收款信息")
    private ReceiveDTO receive;

    @Schema(description = "费用项列表")
    private List<CostItemDTO> costItems;

    @Data
    @Schema(description = "付款信息")
    public static class PaymentDTO {
        @Schema(description = "付款银行")
        private String payBankName;
        @Schema(description = "付款账户名")
        private String payAccountName;
        @Schema(description = "付款银行账号")
        private String payBankAccount;
    }

    @Data
    @Schema(description = "收款信息")
    public static class ReceiveDTO {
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
    public static class CostItemDTO {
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
