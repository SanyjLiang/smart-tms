package com.zeroone.star.project.dto.j8.receivable;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import java.math.BigDecimal;
import java.util.List;

/**
 * <p>
 * 描述：批量核销入参
 * </p>
 * <p>对应表 t_receive_order_verification（收款单-核销记录）</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@Schema(description = "批量核销入参")
public class BatchVerificationDTO {

    @Schema(description = "待核销的收款单ID列表（必须同货主、同企业）", defaultValue = "")
    @NotEmpty(message = "请选择收款单")
    private List<Long> receiveOrderIds;

    @Schema(description = "核销日期", type = "string", format = "date-time", defaultValue = "2026-11-18 10:00:00")
    @NotBlank(message = "核销日期不能为空")
    private String verificationTime;

    @Schema(description = "核销金额,为待核销金额", defaultValue = "1000.0000")
    private BigDecimal verificationAmount;

    @Schema(description = "收款账户Id(t_oa_bank),本接口只接收Id", defaultValue = "1")
    @NotNull(message = "收款账户不能为空")
    private Long bankId;

    @Schema(description = "流水单号", defaultValue = "2026111800001")
    @NotBlank(message = "流水单号不能为空")
    private String sequenceCode;

    @Schema(description = "凭证文件地址（先调上传接口拿到）", defaultValue = "group1/M00/00/00/demo.jpg")
    @NotBlank(message = "核销凭证不能为空")
    private String attachment;

    @Schema(description = "备注", defaultValue = "")
    private String remark;
}
