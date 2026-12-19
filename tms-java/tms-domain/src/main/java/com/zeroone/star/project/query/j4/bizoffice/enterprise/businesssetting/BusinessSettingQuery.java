package com.zeroone.star.project.query.j4.bizoffice.enterprise.businesssetting;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Pattern;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * <p>
 * 描述：业务设置查询条件对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@Data
@Schema(description = "业务设置查询条件对象")
public class BusinessSettingQuery {

    @NotNull(message = "企业ID不能为空")
    @Positive(message = "企业ID必须大于0")
    @Schema(description = "企业ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED,
            type = "integer", format = "int64")
    private Long enterpriseId;

    @NotBlank(message = "业务设置key不能为空")
    @Size(max = 255, message = "业务设置key最多255个字符")
    @Pattern(regexp = "contract_message_receiver|receive_order_message_receiver", message = "不支持的业务设置key")
    @Schema(description = "contract_message_receiver：合同到期提醒人；receive_order_message_receiver：应收账款提醒人",
            example = "contract_message_receiver", requiredMode = Schema.RequiredMode.REQUIRED,
            allowableValues = {"contract_message_receiver", "receive_order_message_receiver"})
    private String settingKey;
}
