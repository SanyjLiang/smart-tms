package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：修改审车传输对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "修改审车数据对象")
public class ReviewDTO extends ReviewAddDTO {

    private static final long serialVersionUID = 1L;

    @Schema(description = "审车表ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "审车记录ID不能为空")
    private Long reviewId;
}
