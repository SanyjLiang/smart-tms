package com.zeroone.star.project.vo.j4.bizoffice.enterprise.businesssetting;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：业务设置显示数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@Data
@Schema(description = "业务设置显示数据对象，未配置时为null", nullable = true)
public class BusinessSettingVO {

    @Schema(description = "主键（业务设置ID）", example = "3")
    private Long businessSettingId;

    @Schema(description = "公司ID（企业ID）", example = "2")
    private Long enterpriseId;

    @Schema(description = "业务设置名称", example = "合同到期提醒人")
    private String settingName;

    @Schema(description = "contract_message_receiver：合同到期提醒人；receive_order_message_receiver：应收账款提醒人",
            example = "contract_message_receiver",
            allowableValues = {"contract_message_receiver", "receive_order_message_receiver"})
    private String settingKey;

    @Schema(description = "提醒人员工ID字符串，多个ID用英文逗号分隔，例如6,7；单个ID例如6；空字符串表示未选择提醒人",
            example = "6,7")
    private String settingValue;

}
