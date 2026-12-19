package com.zeroone.star.project.dto.j4.bizoffice.notice;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：修改通知公告传输数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author akbycnt
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "修改通知公告传输数据对象")
public class NoticeUpdateDTO extends NoticeAddDTO {

    @Schema(description = "通知公告Id", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "通知公告Id不能为空")
    private Long noticeId;
}
