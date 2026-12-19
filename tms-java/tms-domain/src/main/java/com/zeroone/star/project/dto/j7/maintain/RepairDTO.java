package com.zeroone.star.project.dto.j7.maintain;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：修改维修入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "修改维修入参")
public class RepairDTO extends RepairAddDTO {

    private static final long serialVersionUID = 1L;

    @Schema(description = "维修ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "维修ID不能为空")
    private Long repairId;
}
