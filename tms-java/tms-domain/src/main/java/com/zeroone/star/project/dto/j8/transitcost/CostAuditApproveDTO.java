package com.zeroone.star.project.dto.j8.transitcost;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.util.List;

/**
 * <p>
 * 描述：费用审核 批量审核入参
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 七洛1037
 * @version 1.0.0
 */
@Data
@Schema(description = "费用审核 批量审核入参")
public class CostAuditApproveDTO {

    @Schema(description = "费用列表ID列表（一次最多15条）", defaultValue = "[1,2]")
    @NotEmpty(message = "请选择要审核的费用记录")
    private List<Long> ids;

    @Schema(description = "审核结论：2审核通过 3审核驳回", defaultValue = "2")
    @NotNull(message = "审核结论不能为空")
    private Integer result;

    @Schema(description = "审核备注/驳回原因", defaultValue = "")
    private String reason;
}
