package com.zeroone.star.project.query.j7.notify;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：通知/公告列表查询对象（条件、分页）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "通知/公告列表查询对象")
public class NoticeQuery extends PageQuery {

    private static final long serialVersionUID = 1L;

    @Schema(description = "通知类型id（1公告 2动态）", example = "1")
    private Long noticeTypeId;

    @Schema(description = "推送类型（1平台推送 2司机推送）", example = "1")
    private Integer noticePushType;

    @Schema(description = "企业id", example = "1")
    private Long enterpriseId;

    @Schema(description = "标题（模糊匹配）", example = "关于开展安全生产培训的通知")
    private String title;

    @Schema(description = "发布时间起", example = "2026-11-01 00:00:00")
    private LocalDateTime publishTimeStart;

    @Schema(description = "发布时间止", example = "2026-11-30 23:59:59")
    private LocalDateTime publishTimeEnd;
}
