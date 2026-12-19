package com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import lombok.Data;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：流程配置详情任务VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
/**
 * 流程配置--编辑（底下的任务名称、任务说明、审批人类型等等）
 */
@Data
@Schema(description = "流程配置详情任务VO")
public class FlowTaskVO {

    @Schema(description = "节点主键ID", requiredMode = Schema.RequiredMode.REQUIRED, example = "1")
    private Long taskId;

    @Schema(description = "所属流程ID", requiredMode = Schema.RequiredMode.REQUIRED, example = "2")
    private Long flowId;

    @Schema(description = "任务类型：1开始 2审核 3网关 4抄送", requiredMode = Schema.RequiredMode.REQUIRED, example = "2")
    private Integer taskType;

    @Schema(description = "任务名称", requiredMode = Schema.RequiredMode.REQUIRED, example = "审批节点")
    private String taskName;

    @Schema(description = "任务描述", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "财务一级审批")
    private String taskDesc;

    /**
     * 审批人类型、审批人列表
     */
    @Valid
    @Schema(description = "任务配置信息，包含审批人类型、审批人id集合等", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "{\"handlerType\":2,\"configIdList\":[13]}")
    private TaskConfigVO taskConfig;

    @Schema(description = "任务监听器", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "oilCardRechargeCheckTask")
    private String taskListener;

    @Schema(description = "操作代码", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "NONE")
    private String operateCode;

    @Schema(description = "上级节点ID，根节点为\"0\"", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "0")
    private String parentId;

    @Schema(description = "创建时间", requiredMode = Schema.RequiredMode.REQUIRED, example = "2026-11-19 21:22:51")
    private LocalDateTime createTime;

    @Schema(description = "更新时间", requiredMode = Schema.RequiredMode.REQUIRED, example = "2026-11-19 21:22:51")
    private LocalDateTime updateTime;
}
