package com.zeroone.star.project.query.j4.bizoffice.notice;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：通知公告分页查询条件对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author akbycnt
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "通知公告查询条件对象")
public class NoticeQuery extends PageQuery {

    @Schema(description = "关键字，匹配标题、作者、来源")
    private String keywords;

    @Schema(description = "分类Id", type = "integer", format = "int64")
    private Long noticeTypeId;

    @Schema(description = "推送类型 1平台推送 2司机推送", type = "integer", format = "int32")
    private Integer noticePushType;

    @Schema(description = "文号")
    private String documentNumber;

    @Schema(description = "创建人Id", type = "integer", format = "int64")
    private Long createUserId;

    @Schema(description = "创建时间-开始", example = "2026-11-01 00:00:00")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTimeBegin;

    @Schema(description = "创建时间-截止", example = "2026-11-30 23:59:59")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTimeEnd;

    @Schema(description = "发布时间-开始", example = "2026-11-01 00:00:00")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime publishTimeBegin;

    @Schema(description = "发布时间-截止", example = "2026-11-30 23:59:59")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime publishTimeEnd;

    @Schema(description = "是否删除（0 未删除，1 已删除），不传则不限删除状态、返回全部公告",
            type = "integer", format = "int32")
    private Integer isDeleted;
}
