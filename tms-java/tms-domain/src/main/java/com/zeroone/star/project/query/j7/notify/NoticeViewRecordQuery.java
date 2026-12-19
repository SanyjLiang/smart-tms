package com.zeroone.star.project.query.j7.notify;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：通知/公告阅读记录列表查询对象（条件、分页）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "通知/公告阅读记录列表查询对象")
public class NoticeViewRecordQuery extends PageQuery {

    private static final long serialVersionUID = 1L;

    @Schema(description = "通知公告id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long noticeId;

    @Schema(description = "员工id", example = "1001")
    private Long employeeId;

    @Schema(description = "首次查看时间起", example = "2026-11-01 00:00:00")
    private LocalDateTime createTimeStart;

    @Schema(description = "首次查看时间止", example = "2026-11-30 23:59:59")
    private LocalDateTime createTimeEnd;
}
