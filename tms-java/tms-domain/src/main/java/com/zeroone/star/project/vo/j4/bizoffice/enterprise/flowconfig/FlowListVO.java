package com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：流程配置列表VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
@Data
@Schema(description = "流程配置列表VO")
public class FlowListVO {

    @Schema(description = "流程主键ID", requiredMode = Schema.RequiredMode.REQUIRED, example = "1")
    private Long flowId;

    @Schema(description = "流程类型", requiredMode = Schema.RequiredMode.REQUIRED, example = "1")
    private Integer flowType;

    @Schema(description = "流程名称(运单调度审核、油卡充值审核、付款审核、收款审核)", requiredMode = Schema.RequiredMode.REQUIRED, example = "运单调度审核")
    private String flowName;
}
