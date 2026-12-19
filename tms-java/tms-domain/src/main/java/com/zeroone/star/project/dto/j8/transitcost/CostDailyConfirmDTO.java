package com.zeroone.star.project.dto.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;
/**
 * <p>
 * 描述：成本日报确认入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Featheriwit022
 * @version 1.0.0
 */
@Data
@Schema(description = "成本日报确认入参")
public class CostDailyConfirmDTO {

    @Schema(description = "成本日报ID列表")
    private List<Long> ids;

    @Schema(description = "确认状态", defaultValue = "1")
    private Integer confirmFlag;
}