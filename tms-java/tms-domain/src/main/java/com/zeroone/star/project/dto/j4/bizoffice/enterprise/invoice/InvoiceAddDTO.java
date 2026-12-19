package com.zeroone.star.project.dto.j4.bizoffice.enterprise.invoice;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * 新增发票信息数据对象
 */
@Data
@Schema(description = "新增发票信息数据对象")
public class InvoiceAddDTO {

    @NotBlank(message = "开票抬头不能为空")
    @Size(max = 200, message = "开票抬头最多200个字符")
    @Schema(description = "开票抬头", example = "智运物流有限公司",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String invoiceHeads;

    @NotBlank(message = "纳税人识别号不能为空")
    @Size(max = 200, message = "纳税人识别号最多200个字符")
    @Schema(description = "纳税人识别号", example = "91310000XXXXXXXXXX",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String taxpayerIdentificationNumber;

    @NotBlank(message = "银行账户不能为空")
    @Size(max = 200, message = "银行账户最多200个字符")
    @Schema(description = "银行账户", example = "6222021234567890",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String accountNumber;

    @NotBlank(message = "开户行不能为空")
    @Size(max = 200, message = "开户行最多200个字符")
    @Schema(description = "开户行", example = "招商银行",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String bankName;

    @NotNull(message = "禁用状态不能为空")
    @Schema(description = "禁用状态（true 禁用，false 启用）",
            example = "false", requiredMode = Schema.RequiredMode.REQUIRED)
    private Boolean disabledFlag;

    @Size(max = 255, message = "备注最多255个字符")
    @Schema(description = "备注", example = "企业发票信息")
    private String remark;

    @NotNull(message = "企业ID不能为空")
    @Schema(description = "企业ID", example = "2",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Long enterpriseId;

    @Schema(description = "创建人ID", hidden = true)
    private Long createUserId;

    @Schema(description = "创建人名称", hidden = true)
    private String createUserName;
}