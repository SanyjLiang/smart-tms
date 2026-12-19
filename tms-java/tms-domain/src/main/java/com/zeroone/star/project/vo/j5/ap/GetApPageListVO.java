package com.zeroone.star.project.vo.j5.ap;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.math.BigDecimal;
import java.util.Date;
@Schema(description = "付款单分页查询VO")
@Data
public class GetApPageListVO {
    @Schema(description = "付款单号", example = "TFK202603280008")
    private String payOrderNumber;
    @Schema(description = "运单号", example = "TYD202603250009")
    private String waybillNumber;
    @Schema(description = "货主名称", example = "易运科技有限公司")
    private String shipperName;
    @Schema(description = "司机")
    private DriverInfo driver;
    @Schema(description = "车辆", example = "豫C8763S")
    private VehicleInfo vehicle;
    @Schema(description = "车队")
    private Long fleet;
    @Schema(description = "箱号")
    private String containerNumber;
    @Schema(description = "审核状态(1待审核 2审核中 3通过 4驳回 5抄送 9撤销)", example = "1")
    private int auditStatus;
    @Schema(description = "审批人,创建人,审核人", example = "枭首")
    private int createUserId;
    @Schema(description = "付款状态", example = "0", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private int payStatus;
    @Schema(description = "应付金额", example = "9000", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private BigDecimal payableCashAmount;
    @Schema(description = "已付金额", example = "0", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private BigDecimal paidAmount;
    @Schema(description = "利润", example = "0", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private BigDecimal profitAmount;
    @Schema(description = "回单")
    private String receiptAttachment;
    @Schema(description = "所属企业")
    private BigDecimal enterpriseId;
    @Schema(description = "备注")
    private String remark;
    @Schema(description = "创建人")
    private String createUser;
    @Schema(description = "创建时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH-mm-ss",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH-mm-ss")
    private Date createTime;
    @Schema(description = "收款信息")
    private ReceiveInfoVO receiveInfoVO;
    @Schema(description = "付款信息(付款账户，支付人，支付时间)")
    private PaymentInfoVO paymentInfoVO;
    @Schema(description = "核销信息（核销人，核销时间）")
    private VerificationInfoVO verificationInfoVO;

    @Data
    public static class DriverInfo {
        @Schema(description = "司机ID")
        private Long driverId;
        @Schema(description = "司机姓名")
        private String driverName;
        @Schema(description = "司机手机号")
        private String telephone;
    }

    @Data
    public static class VehicleInfo {
        @Schema(description = "车辆ID")
        private Long vehicleId;
        @Schema(description = "车牌号")
        private String vehicleNumber;
    }

    @Data
    public static class ReceiveInfoVO {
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
    public static class PaymentInfoVO {
        @Schema(description = "付款银行")
        private String payBankName;
        @Schema(description = "付款账户名")
        private String payAccountName;
        @Schema(description = "付款银行账号")
        private String payBankAccount;
        @Schema(description = "支付人")
        private String payUserName;
        @Schema(description = "支付时间")
        @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
        private Date payTime;
    }

    @Data
    public static class VerificationInfoVO {
        @Schema(description = "核销人")
        private String verificationUserName;
        @Schema(description = "核销时间")
        @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
        private Date verificationTime;
    }
}
