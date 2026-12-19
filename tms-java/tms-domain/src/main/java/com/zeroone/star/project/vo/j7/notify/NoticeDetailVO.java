package com.zeroone.star.project.vo.j7.notify;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 描述：通知/公告详情数据对象（修改或查看详情时用于填充表单内容，包含完整数据）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@Schema(description = "通知/公告详情数据对象")
public class NoticeDetailVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "通知公告id", example = "1")
    private Long noticeId;

    @Schema(description = "类型id（1公告 2动态）", example = "1")
    private Long noticeTypeId;

    @Schema(description = "推送类型（1平台推送 2司机推送）", example = "1")
    private Integer noticePushType;

    @Schema(description = "企业id", example = "1")
    private Long enterpriseId;

    @Schema(description = "标题", example = "关于开展安全生产培训的通知")
    private String title;

    @Schema(description = "是否全部可见", example = "false")
    private Boolean allVisibleFlag;

    @Schema(description = "是否定时发布", example = "false")
    private Boolean scheduledPublishFlag;

    @Schema(description = "发布时间", example = "2026-11-21 09:00:00")
    private LocalDateTime publishTime;

    @Schema(description = "文本内容", example = "各部门请注意……")
    private String contentText;

    @Schema(description = "html内容", example = "<p>各部门请注意……</p>")
    private String contentHtml;

    @Schema(description = "附件", example = "https://oss.example.com/file/notice.pdf")
    private String attachment;

    @Schema(description = "页面浏览量pv", example = "128")
    private Integer pageViewCount;

    @Schema(description = "用户浏览量uv", example = "64")
    private Integer userViewCount;

    @Schema(description = "来源", example = "总部行政部")
    private String source;

    @Schema(description = "作者", example = "张三")
    private String author;

    @Schema(description = "文号，如：1024创新实验室发〔2022〕字第36号", example = "1024创新实验室发〔2022〕字第36号")
    private String documentNumber;

    @Schema(description = "创建人id", example = "1001")
    private Long createUserId;

    @Schema(description = "更新时间", example = "2026-11-21 10:00:00")
    private LocalDateTime updateTime;

    @Schema(description = "创建时间", example = "2026-11-20 15:30:00")
    private LocalDateTime createTime;

    @Schema(description = "可见范围列表（allVisibleFlag为false时有效）")
    private List<NoticeVisibleRangeVO> visibleRanges;
}
