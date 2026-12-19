package com.zeroone.star.project.dto.j9.certificate;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.util.List;

/**
 * 到期提醒时间设置请求
 * 对应表：t_expire_reminder_time（整串设置保存到 config 字段）
 */
@Data
@Schema(description = "到期提醒时间设置请求")
public class CertificateReminderSettingDTO {

    @Schema(description = "各证件类型的提醒天数设置", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "提醒设置不能为空")
    @Size(max = 11, message = "证件类型最多11项")
    @Valid
    private List<@NotNull(message = "提醒设置项不能为空") CertificateReminderTimeDTO> typeList;
}
