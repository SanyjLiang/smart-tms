package com.zeroone.star.project.dto.j7.oil.oilm;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>描述：修改油卡数据传输对象</p>
 * <p>版权：&copy;01星球</p>
 * @author jiuwei
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "修改油卡数据传输对象")
public class OilCardModifyDTO extends OilCardAddDTO {

    @Schema(description = "油卡ID", example = "278319282931")
    @NotNull(message = "油卡ID不能为空")
    private Long oilCardId;
}
