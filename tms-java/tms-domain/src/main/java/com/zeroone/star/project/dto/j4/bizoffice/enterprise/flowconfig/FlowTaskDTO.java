package com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：流程节点DTO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
/**
 * 修改内层流程节点信息
 * 每个节点的配置信息（"点开编辑审核节点后看到的信息"）
 * 审批节点
 * -任务名称、任务描述、审批人类型这一层
 */
@Data
@Schema(description = "流程节点DTO")
public class FlowTaskDTO {

    @Schema(description = "节点主键ID（修改传，新增不传）", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "25")
    private Long taskId;

    @NotNull(message = "任务名称不能为空")
    @Schema(description = "任务名称", requiredMode = Schema.RequiredMode.REQUIRED, example = "审批节点")
    private String taskName;

    /**
     * "开始节点"和"审批 抄送节点"的配置信息有差异，需要根据任务类型来确定
     * todo 后期需要service层联动校验
     */
    @NotNull(message = "任务类型不能为空")
    @Schema(description = "任务类型：1开始 2审核 3网关 4抄送", requiredMode = Schema.RequiredMode.REQUIRED, example = "2")
    private Integer taskType;

    @Schema(description = "任务描述", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "财务一级审批")
    private String taskDesc;

    @Valid
    @Schema(description = "任务配置信息，包含审批人类型、审批人id集合等", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "{\"handlerType\":2,\"configIdList\":[13]}")
    private TaskConfigDTO taskConfig;

    @Schema(description = "任务监听器", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "oilCardRechargeCheckTask")
    private String taskListener;

    @Schema(description = "操作代码", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "NONE")
    private String operateCode;

    @Schema(description = "上级任务ID", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "0")
    private String parentId;
}
