package com.zeroone.star.project.vo.j9.certificate;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 单项证件到期提醒时间
 * 对应表：t_expire_reminder_time（config 字段按证件类型拆开返回）
 */
@Data
@Schema(description = "单项证件到期提醒时间")
public class CertificateReminderTimeVO {

    @Schema(description = "证件类型：1-身份证，2-驾驶证，3-车辆行驶证，4-从业资格证，5-挂车行驶证，"
            + "6-货主合同，7-司机合同，8-商业险，9-交强险，10-道路运输许可证，11-挂靠企业道运证",
            example = "3")
    private Integer type;

    @Schema(description = "提醒天数，取值 0~365", example = "3")
    private Integer days;
}
