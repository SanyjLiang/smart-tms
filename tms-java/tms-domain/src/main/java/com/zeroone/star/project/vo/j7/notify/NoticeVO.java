package com.zeroone.star.project.vo.j7.notify;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：通知/公告列表项数据对象（列表中每条数据只包含关键数据，完整数据通过详情接口获取）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@Schema(description = "通知/公告列表项数据对象")
public class NoticeVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "通知公告id", example = "1")
    private Long noticeId;

    @Schema(description = "类型id（1公告 2动态）", example = "1")
    private Long noticeTypeId;

    @Schema(description = "推送类型（1平台推送 2司机推送）", example = "1")
    private Integer noticePushType;

    @Schema(description = "标题", example = "关于开展安全生产培训的通知")
    private String title;

    @Schema(description = "是否定时发布", example = "false")
    private Boolean scheduledPublishFlag;

    @Schema(description = "发布时间", example = "2026-11-21 09:00:00")
    private LocalDateTime publishTime;

    @Schema(description = "来源", example = "总部行政部")
    private String source;

    @Schema(description = "作者", example = "张三")
    private String author;

    @Schema(description = "页面浏览量pv", example = "128")
    private Integer pageViewCount;

    @Schema(description = "用户浏览量uv", example = "64")
    private Integer userViewCount;

    @Schema(description = "创建时间", example = "2026-11-20 15:30:00")
    private LocalDateTime createTime;
}
