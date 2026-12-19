package com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>
 * 描述：新建OA银行信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
@Data
@Schema(description = "新建银行信息")
public class BankAddDTO {

    @Schema(description = "开户银行", example = "中国工商银行", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "开户银行不能为空")
    @Size(max = 255, message = "开户银行最多255个字符")
    private String bankName;

    @Schema(description = "账户名称", example = "上海某某物流有限公司", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "账户名称不能为空")
    @Size(max = 255, message = "账户名称最多255个字符")
    private String accountName;

    @Schema(description = "账号", example = "6222020202020202020", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "账号不能为空")
    @Size(max = 255, message = "账号最多255个字符")
    private String accountNumber;

    @Schema(description = "备注", example = "备注信息")
    @Size(max = 255, message = "备注最多255个字符")
    private String remark;

    @Schema(description = "是否对公", example = "true", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "是否对公不能为空")
    private Boolean businessFlag;

    @Schema(description = "企业ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "企业不能为空")
    private Long enterpriseId;

    @Schema(description = "禁用状态", example = "false", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "禁用状态不能为空")
    private Boolean disabledFlag;
}
