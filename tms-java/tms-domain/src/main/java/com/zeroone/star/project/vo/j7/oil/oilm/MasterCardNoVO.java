package com.zeroone.star.project.vo.j7.oil.oilm;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>描述：主卡编号列表项</p>
 * <p>版权：&copy;01星球</p>
 * @author jiuwei
 * @version 1.0.0
 */
@Data
@Schema(description = "主卡编号列表项")
public class MasterCardNoVO {

    @Schema(description = "主卡ID（唯一标识）", example = "278319282931")
    private Long oilCardId;

    @Schema(description = "主卡卡号", example = "278319282931")
    private String oilCardNo;
}
