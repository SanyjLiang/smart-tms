package com.zeroone.star.project.vo.j7.notify;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：通知/公告可见范围数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@Schema(description = "通知/公告可见范围数据对象")
public class NoticeVisibleRangeVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "数据类型（1员工 2部门）", example = "1")
    private Integer dataType;

    @Schema(description = "员工or部门id", example = "1001")
    private Long dataId;

    @Schema(description = "创建时间", example = "2026-11-20 15:30:00")
    private LocalDateTime createTime;
}
