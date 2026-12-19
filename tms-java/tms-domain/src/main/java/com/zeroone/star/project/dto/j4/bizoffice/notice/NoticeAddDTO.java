package com.zeroone.star.project.dto.j4.bizoffice.notice;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 描述：新增通知公告传输数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author akbycnt
 * @version 1.0.0
 */
@Data
@Schema(description = "新增通知公告传输数据对象")
public class NoticeAddDTO {

    @Schema(description = "标题", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "标题不能为空")
    @Size(max = 200)
    private String title;

    @Schema(description = "分类Id（通知类型Id，字典见t_notice_type）", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "分类不能为空")
    private Long noticeTypeId;

    @Schema(description = "推送类型 1平台推送 2司机推送，不传默认1")
    private Integer noticePushType;

    @Schema(description = "是否全部可见，false时按可见范围列表推送", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "是否全部可见不能为空")
    private Boolean allVisibleFlag;

    @Schema(description = "可见范围列表，allVisibleFlag为true时忽略")
    @Valid
    private List<NoticeVisibleRangeDTO> visibleRangeList;

    @Schema(description = "是否定时发布", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "是否定时发布不能为空")
    private Boolean scheduledPublishFlag;

    @Schema(description = "发布时间，定时发布时为未来时间", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "发布时间不能为空")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime publishTime;

    @Schema(description = "纯文本内容，不传则服务端由HTML内容提取")
    private String contentText;

    @Schema(description = "HTML内容", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "HTML内容不能为空")
    private String contentHtml;

    @Schema(description = "附件文件地址（key）列表，无附件传空数组")
    private List<String> attachment;

    @Schema(description = "作者", requiredMode = Schema.RequiredMode.REQUIRED)
    @Size(max = 1000, message = "作者长度不能超过1000个字符")
    private String author;

    @Schema(description = "来源", requiredMode = Schema.RequiredMode.REQUIRED)
    @Size(max = 1000, message = "来源长度不能超过1000个字符")
    private String source;

    @Schema(description = "文号")
    @Size(max = 1000, message = "文号长度不能超过1000个字符")
    private String documentNumber;
}
