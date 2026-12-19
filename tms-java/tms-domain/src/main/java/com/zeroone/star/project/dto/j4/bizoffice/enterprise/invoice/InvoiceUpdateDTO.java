package com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * 修改发票信息数据对象
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "修改发票信息数据对象")
public class InvoiceUpdateDTO extends InvoiceAddDTO {

    @NotNull(message = "发票信息ID不能为空")
    @Positive(message = "发票信息ID必须大于0")
    @Schema(description = "发票信息ID", example = "1",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Long invoiceId;
}
