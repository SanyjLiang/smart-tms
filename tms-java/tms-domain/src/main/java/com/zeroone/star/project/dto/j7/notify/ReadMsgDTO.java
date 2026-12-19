package com.zeroone.star.project.dto.j7.notify;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * 标记已读对象
 */
@Data
@Schema(description = "标记已读对象")
public class ReadMsgDTO {

    @NotNull(message = "消息id不能为空")
    @Schema(description = "消息id")
    private Long msgId;
}
