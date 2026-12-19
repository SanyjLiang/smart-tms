package com.zeroone.star.project.dto.j4.bizoffice.pic;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：APP轮播启用/禁用传输数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 年年年年
 * @version 1.0.0
 */
@Schema(description = "APP轮播启用/禁用DTO")
@Data
public class PicEnableDTO {
    @NotNull(message = "主键id不能为空")
    @Schema(description = "主键id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long picId;

    @NotNull(message = "是否启用不能为空")
    @Schema(description = "是否启用：true 启用，false 禁用", example = "true",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private Boolean enableFlag;
}
