package com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import java.util.List;

/**
 * <p>
 * 描述：流程配置DTO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
/**
 * 修改外层流程配置
 * 外层
 * 油卡充值审核
 * -开始节点、审批节点、抄送节点这一层
 */
@Data
@Schema(description = "修改流程配置DTO")
public class FlowConfigDTO {

    @NotNull(message = "流程ID不能为空")
    @Schema(description = "流程主键ID", requiredMode = Schema.RequiredMode.REQUIRED, example = "1")
    private Long flowId;

    @NotBlank(message = "流程名称不能为空")
    @Schema(description = "流程名称：运单调度审核、油卡充值审核、付款审核、收款审核", requiredMode = Schema.RequiredMode.REQUIRED, example = "运单调度审核")
    private String flowName;

    @NotNull(message = "流程类型不能为空")
    @Schema(description = "流程类型：1、2、3、4", requiredMode = Schema.RequiredMode.REQUIRED, example = "1")
    private Integer flowType;

    //流程节点列表允许为空
    @Valid //只校验列表内部"每一个节点对象"的字段规则，不校验列表本身是否有元素
    @Schema(description = "流程节点列表", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "[]")
    private List<FlowTaskDTO> taskList;
}
