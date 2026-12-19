package com.zeroone.star.project.vo.j4.bizoffice.enterprise.businesssetting;

import com.fasterxml.jackson.annotation.JsonInclude;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.media.Schema;

/**
 * <p>
 * 描述：业务设置查询响应，未配置时仍保留data字段
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@Schema(description = "业务设置查询响应", requiredProperties = {"code", "message", "data"})
public class BusinessSettingResponseVO extends JsonVO<BusinessSettingVO> {

    public BusinessSettingResponseVO(BusinessSettingVO data) {
        super(ResultStatus.SUCCESS.getCode(), ResultStatus.SUCCESS.getMessage(), data);
    }

    @Override
    @JsonInclude(JsonInclude.Include.ALWAYS)
    @Schema(description = "指定业务设置；未配置时固定返回null，已配置但没有选择提醒人时settingValue为空字符串",
            nullable = true, requiredMode = Schema.RequiredMode.REQUIRED)
    public BusinessSettingVO getData() {
        return super.getData();
    }
}
