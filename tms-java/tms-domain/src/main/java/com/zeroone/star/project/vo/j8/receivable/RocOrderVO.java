package com.zeroone.star.project.vo.j8.receivable;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.math.BigDecimal;
import java.util.Date;
import java.util.List;

/**
 * <p>
 * 描述： 收款单详细信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 影
 * @version 1.0.0
 */

@Schema(description = "收款单详细信息")
@Data
public class RocOrderVO {

    @Schema(description = "收款单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long receiveOrderId;

    @Schema(description = "收款单号")
    private String receiveOrderNumber;

    @Schema(description = "货主ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long shipperId;

    @Schema(description = "货主名称", example = "速运科技", requiredMode = Schema.RequiredMode.REQUIRED)
    private String shortName;

    @Schema(description = "本次应收总额", example = "9500", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal totalAmount;

    @Schema(description = "已核销金额", example = "9500", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal payAmount;

    @Schema(description = "未核销金额", example = "9500", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal remainAmount;

    @Schema(description = "应收对账备注", example = "货物尾款")
    private String checkRemark;

    @Schema(description = "是否需要开票", example = "0-否 | 1-是", requiredMode = Schema.RequiredMode.REQUIRED)
    private Byte makeInvoiceFlag;

    @Schema(description = "税点", example = "9", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal taxPoint;

    @Schema(description = "核算凭证")
    private String attachment;

    @Schema(description = "对账单")
    private String checkAttachment;

    @Schema(description = "核算附件")
    private String billAttachment;

    @Schema(description = "业务日期", example = "2026-03", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM")
    private Date businessDate;

    @Schema(description = "创建人id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long createUserId;

    @Schema(description = "创建人", example = "智运", requiredMode = Schema.RequiredMode.REQUIRED)
    private String createUserName;

    @Schema(description = "创建时间", example = "2026-03-28 02:45:42", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date createTime;

    @Schema(description = "收货人",example = "周芷若", requiredMode = Schema.RequiredMode.REQUIRED)
    private String consignee;

    @Schema(description = "收货人电话",example = "18900001010001", requiredMode = Schema.RequiredMode.REQUIRED)
    private String telephone;

    @Schema(description = "邮箱",example = "18900001010001@163.com", requiredMode = Schema.RequiredMode.REQUIRED)
    private String email;

    @Schema(description = "核算状态（1 待核算、2 已核算）")
    private Integer checkStatus;

    @Schema(description = "核算人")
    private String checkUserName;

    @Schema(description = "核算时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    private Date checkTime;

    @Schema(description = "开票状态")
    private Integer invoiceStatus;

    @Schema(description = "核销状态")
    private Integer verificationFlag;

    @Schema(description = "作废状态（0 正常、1 已作废）")
    private Integer deletedFlag;

    @Schema(description = "作废原因")
    private String deleteRemark;

    @Schema(description = "关联运单费用")
    private List<WaybillCharge> waybillCharges;

    @Schema(description = "开票信息")
    private List<InvoiceVO> invoices;

    @Schema(description = "邮寄信息")
    private List<MailAddress> mailAddresses;

    @Schema(description = "核销记录")
    private List<VerificationRecord> verificationRecords;

    @Schema(description = "收款单关联运单及费用")
    public record WaybillCharge(Long waybillId, String waybillNumber, BigDecimal receiveAmount, String remark) {}

    @Schema(description = "收款单邮寄地址")
    public record MailAddress(Long id, String receivePerson, String receivePersonPhone, String receiveProvinceName,
                              String receiveCityName, String receiveDistrictName, String receiveAddress, String email) {}

    @Schema(description = "收款单核销记录")
    public record VerificationRecord(Long recordId,
                                     @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8") Date verificationTime,
                                     BigDecimal verificationAmount, String sequenceCode, String remark) {}
}
