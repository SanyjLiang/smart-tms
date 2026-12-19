package com.zeroone.star.project.dto.j4.bizoffice.flow;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

/**
 * <p>
 * 描述：发布评论数据传输对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
@Schema(description = "发布评论数据传输对象")
public class AddCommentDTO {

    /**
     * 流程实例ID
     */
    @NotNull(message = "实例ID不能为空")
    @Positive(message = "实例ID必须为正数")
    @Schema(description = "流程实例ID", example = "105", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long instanceId;

    /**
     * 当前节点ID，取审批详情返回的 currentTaskId
     */
    @NotNull(message = "当前任务ID不能为空")
    @Positive(message = "当前任务ID必须为正数")
    @Schema(description = "当前节点ID，取审批详情返回的 currentTaskId", example = "89", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long currentTaskId;

    /**
     * 评论内容
     */
    @NotBlank(message = "评论内容不能为空")
    @Size(max = 255, message = "评论内容最多255个字符")
    @Schema(description = "评论内容", example = "我看看", requiredMode = Schema.RequiredMode.REQUIRED)
    private String content;
}
