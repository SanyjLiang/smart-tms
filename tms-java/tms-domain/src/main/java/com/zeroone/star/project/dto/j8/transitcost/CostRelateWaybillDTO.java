package com.zeroone.star.project.dto.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.util.List;

/**
 * <p>
 * 描述：费用 关联/取消关联运单入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 七洛1037
 * @version 1.0.0
 */
@Data
@Schema(description = "费用 关联/取消关联运单入参")
public class CostRelateWaybillDTO {

    @Schema(description = "费用列表ID列表（一次最多15条）", defaultValue = "[1,2]")
    @NotEmpty(message = "请选择费用记录")
    private List<Long> costIds;

    @Schema(description = "运单ID", defaultValue = "1")
    @NotNull(message = "运单不能为空")
    private Long waybillId;
}
