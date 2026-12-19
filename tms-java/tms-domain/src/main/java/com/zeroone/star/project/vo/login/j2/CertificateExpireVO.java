package com.zeroone.star.project.vo.login.j2;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>描述：证件过期分析展示对象</p>
 *
 * @author 你的名字
 * @version 1.0.0
 */
@Data
@Schema(description = "证件过期分析")
public class CertificateExpireVO {

    @Schema(description = "已到期数量", example = "1")
    private Long expiredCount;

    @Schema(description = "3天内到期数量", example = "2")
    private Long within3DaysCount;

    @Schema(description = "7天内到期数量", example = "3")
    private Long within7DaysCount;

    @Schema(description = "15天内到期数量", example = "4")
    private Long within15DaysCount;

    @Schema(description = "30天内到期数量", example = "5")
    private Long within30DaysCount;

    @Schema(description = "未到期数量", example = "3")
    private Long notExpiredCount;
}
