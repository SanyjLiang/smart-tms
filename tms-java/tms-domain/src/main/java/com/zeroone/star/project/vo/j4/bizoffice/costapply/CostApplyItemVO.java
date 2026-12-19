package com.zeroone.star.project.vo.j4.bizoffice.costapply;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import java.math.BigDecimal;

/**
 * <p>
 * 费用申请明细行VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author MaxEliott
 * @Version 1.0.0
 */

@Data
@Schema(description = "费用申请明细行VO")
public class CostApplyItemVO {
    @Schema(description = "序号")
    private Integer sort;

    @Schema(description = "报销项目")
    private String itemName;

    @Schema(description = "报销金额")
    private BigDecimal itemAmount;

    @Schema(description = "摘要")
    private String summary;
}
