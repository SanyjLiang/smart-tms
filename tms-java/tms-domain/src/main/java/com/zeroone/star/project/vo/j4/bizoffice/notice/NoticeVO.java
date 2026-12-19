package com.zeroone.star.project.vo.j4.bizoffice.notice;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeVisibleRangeDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 描述：通知公告列表显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author akbycnt
 * @version 1.0.0
 */
@Data
@Schema(description = "通知公告列表显示对象")
public class NoticeVO {

    @Schema(description = "通知公告Id", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long noticeId;

    @Schema(description = "标题", requiredMode = Schema.RequiredMode.REQUIRED)
    private String title;

    @Schema(description = "分类Id", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long noticeTypeId;

    @Schema(description = "分类名称")
    private String noticeTypeName;

    @Schema(description = "推送类型 1平台推送 2司机推送，列表页按此分tab")
    private Integer noticePushType;

    @Schema(description = "是否全部可见")
    private Boolean allVisibleFlag;

    @Schema(description = "可见范围列表，allVisibleFlag为false时才有值")
    private List<NoticeVisibleRangeDTO> visibleRangeList;

    @Schema(description = "是否已发布，由发布时间与当前时间比较得出")
    private Boolean publishFlag;

    @Schema(description = "发布时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime publishTime;

    @Schema(description = "作者")
    private String author;

    @Schema(description = "来源")
    private String source;

    @Schema(description = "文号")
    private String documentNumber;

    @Schema(description = "页面浏览量")
    private Integer pageViewCount;

    @Schema(description = "用户浏览量")
    private Integer userViewCount;

    @Schema(description = "创建人Id")
    private Long createUserId;

    @Schema(description = "创建人名称")
    private String createUserName;

    @Schema(description = "创建时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;

    @Schema(description = "删除状态 0未删除 1已删除", example = "0")
    private Integer isDeleted;
}
