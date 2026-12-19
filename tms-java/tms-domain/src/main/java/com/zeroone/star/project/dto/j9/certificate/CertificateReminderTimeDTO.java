package com.zeroone.star.project.dto.j9.certificate;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * 单项证件到期提醒设置
 * 用于「修改到期时间设置」请求体中的每一项
 */
@Data
@Schema(description = "单项证件到期提醒设置")
public class CertificateReminderTimeDTO {

    @Schema(description = "证件类型：1-身份证，2-驾驶证，3-车辆行驶证，4-从业资格证，5-挂车行驶证，"
            + "6-货主合同，7-司机合同，8-商业险，9-交强险，10-道路运输许可证，11-挂靠企业道运证",
            example = "3", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "证件类型不能为空")
    @Min(value = 1, message = "证件类型只能是1~11")
    @Max(value = 11, message = "证件类型只能是1~11")
    private Integer type;

    @Schema(description = "提醒天数，取值 0~365", example = "3",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "提醒天数不能为空")
    @Min(value = 0, message = "提醒天数不能小于0")
    @Max(value = 365, message = "提醒天数不能超过365")
    private Integer days;
}
