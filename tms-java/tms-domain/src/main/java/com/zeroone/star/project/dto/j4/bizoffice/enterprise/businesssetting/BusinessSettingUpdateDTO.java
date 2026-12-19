package com.zeroone.star.project.dto.j4.bizoffice.enterprise.businesssetting;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>
 * 描述：更新业务设置数据传输对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@Data
@Schema(description = "更新业务设置数据传输对象")
public class BusinessSettingUpdateDTO {

    @Schema(description = "主键（业务设置ID）", example = "3")
    @Positive(message = "业务设置ID必须为正数")
    private Long businessSettingId;

    @Schema(description = "公司ID（企业ID）", example = "2", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "企业ID不能为空")
    @Positive(message = "企业ID必须为正数")
    private Long enterpriseId;

    @Schema(description = "业务设置名称", example = "合同到期提醒人")
    @Size(max = 255, message = "业务设置名称最多255个字符")
    private String settingName;

    @Schema(description = "业务设置key", example = "contract_message_receiver",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "业务设置key不能为空")
    @Size(max = 255, message = "业务设置key最多255个字符")
    private String settingKey;

    @Schema(description = "业务设置内容，员工ID字符串，多个ID用英文逗号拼接（如6,7）；空字符串表示清空内容",
            example = "6,7",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "业务设置内容不能为null，清空内容请传空字符串")
    private String settingValue;

}
