package com.zeroone.star.project.vo.j4.bizoffice.flow;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

/**
 * 审批流详情中的评论VO
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
@Schema(description = "审批流详情评论")
public class CommentVO {
    /**
     * 评论人名称
     */
    @Schema(description = "评论人名称", example = "刁杜", requiredMode = Schema.RequiredMode.REQUIRED)
    private String creatorName;

    /**
     * 评论内容
     */
    @Schema(description = "评论内容", example = "我看看", requiredMode = Schema.RequiredMode.REQUIRED)
    private String content;

    /**
     * 评论时间
     */
    @Schema(description = "创建时间（评论时间）", example = "2026-03-28 10:31:23", requiredMode = Schema.RequiredMode.REQUIRED)
    private String createTime;
}