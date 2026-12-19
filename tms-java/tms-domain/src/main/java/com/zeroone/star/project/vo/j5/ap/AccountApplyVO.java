package com.zeroone.star.project.vo.j5.ap;
import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;
import java.math.BigDecimal;
import java.util.Date;
@Schema(description = "业务模型命名VO")
@Data
public class AccountApplyVO {
    @Schema(description = "运单号", example = "SO202611200001", requiredMode = Schema.RequiredMode.REQUIRED)
    private String waybillNumber;
    @Schema(description = "货主名称", example = "易运科技有限公司", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String shipperName;
    @Schema(description = "司机",  requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Long driverId;
    @Schema(description = "车辆", example = "豫C8763S", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Long vehicleId;
    @Schema(description = "车队")
    private Long fleetId;
    @Schema(description = "箱号")
    private String containerNumber;
    @Schema(description = "审核状态(1是待审核)", example = "1", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private int auditStatus;
    @Schema(description = "审批人,创建人,审核人", example = "枭首", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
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
    @Schema(description = "创建时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH-mm-ss",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH-mm-ss")
    private Date createTime;
    @Schema(description = "核销备注")
    private BigDecimal verificationRemark;
    @Schema(description = "核销时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH-mm-ss",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH-mm-ss")
    private Date verificationTime;
    @Schema(description = "收款账户")
    private String receiveOrderNumber;
}
