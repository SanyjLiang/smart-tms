package com.zeroone.star.project.dto.j4.bizoffice.pic;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：APP轮播修改传输数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 年年年年
 * @version 1.0.0
 */
@Schema(description = "APP轮播修改DTO")
@Data
public class PicDTO extends PicAddDTO {
    @NotNull(message = "主键id不能为空")
    @Schema(description = "主键id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long picId;
}
