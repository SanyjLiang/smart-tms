package com.zeroone.star.project.vo.j8.receivable;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.math.BigDecimal;
import java.util.Date;

/**
 * <p>
 * 描述： 应收核算列表展示
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 影
 * @version 1.0.0
 */

@Schema(description = "应收核算列表展示")
@Data
public class RocShowVO {

    @Schema(description = "收款单ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long receiveOrderId;

    @Schema(description = "收款单号")
    private String receiveOrderNumber;

    @Schema(description = "货主ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long shipperId;

    @Schema(description = "货主简称", example = "速运科技", requiredMode = Schema.RequiredMode.REQUIRED)
    private String shortName;

    @Schema(description = "货主全称", example = "易云科技有限公司")
    private String consignor;

    @Schema(description = "本次应收总额", example = "9500", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal totalAmount;

    @Schema(description = "业务日期", example = "2026-03", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM")
    private Date businessDate;

    @Schema(description = "是否需要开票", example = "0-否 | 1-是", requiredMode = Schema.RequiredMode.REQUIRED)
    private Byte makeInvoiceFlag;

    @Schema(description = "受票方抬头", example = "速运科技有限公司", requiredMode = Schema.RequiredMode.REQUIRED)
    private String invoiceName;

    @Schema(description = "开票状态", example = "0-已开票 |1-待开票 |2-部分开票|3-作废", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer invoiceStatus;

    @Schema(description = "核算状态（1 待核算、2 已核算）")
    private Integer checkStatus;

    @Schema(description = "作废状态（0 正常、1 已作废）")
    private Integer deletedFlag;

    @Schema(description = "税点", example = "9", requiredMode = Schema.RequiredMode.REQUIRED)
    private BigDecimal taxPoint;

    @Schema(description = "应收对账备注", example = "货物尾款")
    private String checkRemark;

    @Schema(description = "核算附件")
    private String attachment;

    @Schema(description = "核销状态", example = "0-未核销 | 1-已核销", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer verificationFlag;

    @Schema(description = "作废备注(只有 已作废 展示列表拥有该字段)", example = "金额对不上")
    private String deleteRemark;

    @Schema(description = "创建人id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long createUserId;

    @Schema(description = "创建人", example = "智运", requiredMode = Schema.RequiredMode.REQUIRED)
    private String createUserName;

    @Schema(description = "创建时间", example = "2026-03-28 02:45:42", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss",timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date createTime;

}
