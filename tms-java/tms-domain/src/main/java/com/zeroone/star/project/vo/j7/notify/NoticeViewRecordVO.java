package com.zeroone.star.project.vo.j7.notify;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：通知/公告阅读记录数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@Schema(description = "通知/公告阅读记录数据对象")
public class NoticeViewRecordVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "通知公告id", example = "1")
    private Long noticeId;

    @Schema(description = "员工id", example = "1001")
    private Long employeeId;

    @Schema(description = "查看次数", example = "5")
    private Integer pageViewCount;

    @Schema(description = "首次ip", example = "192.168.1.10")
    private String firstIp;

    @Schema(description = "首次用户设备等标识", example = "Mozilla/5.0 (Windows NT 10.0; Win64; x64)")
    private String firstUserAgent;

    @Schema(description = "最后一次ip", example = "192.168.1.10")
    private String lastIp;

    @Schema(description = "最后一次用户设备等标识", example = "Mozilla/5.0 (Windows NT 10.0; Win64; x64)")
    private String lastUserAgent;

    @Schema(description = "首次查看时间", example = "2026-11-20 16:00:00")
    private LocalDateTime createTime;

    @Schema(description = "最后一次查看时间", example = "2026-11-21 09:30:00")
    private LocalDateTime updateTime;
}
