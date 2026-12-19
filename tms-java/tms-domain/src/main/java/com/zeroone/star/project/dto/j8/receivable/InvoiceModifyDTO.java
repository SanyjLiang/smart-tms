package com.zeroone.star.project.dto.j8.receivable;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.math.BigDecimal;
/**
 * <p>
 * 描述：修改开票信息入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Violet Evergarden
 * @version 1.0.0
 */

@Data
@Schema(description = "修改开票信息入参")
public class InvoiceModifyDTO {

    @Schema(description = "开票信息ID", defaultValue = "1")
    @NotNull(message = "开票信息ID不能为空")
    private Long receiveOrderInvoiceId;

    @Schema(description = "开票抬头", defaultValue = "")
    private String invoiceName;

    @Schema(description = "纳税人识别号", defaultValue = "")
    private String invoiceNo;

    @Schema(description = "开票金额", defaultValue = "")
    @NotNull(message = "开票金额不能为空")
    private BigDecimal invoiceAmount;

    @Schema(description = "开票备注", defaultValue = "")
    private String remark;
}
