package com.zeroone.star.project.vo.j9.certificate;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;

/**
 * 到期提醒时间设置（查询返回）
 * 外层包一层 typeList，与前端期望的 { typeList: [...] } 结构一致；
 * 对应表：t_expire_reminder_time 的 config 字段（存的就是 {"typeList":[...]} 这一串 JSON）
 */
@Data
@Schema(description = "到期提醒时间设置")
public class CertificateReminderSettingVO {

    @Schema(description = "各证件类型的提醒天数设置")
    private List<CertificateReminderTimeVO> typeList;
}
