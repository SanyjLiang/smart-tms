package com.zeroone.star.project.dto.j4.bizoffice.flow;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

import java.util.List;

/**
 * <p>
 * 描述：审核审批（支持批量）数据传输对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 */
@Data
@AllArgsConstructor
@NoArgsConstructor
@Schema(description = "审核审批（支持批量）数据传输对象")
public class AuditDTO {

    /**
     * 实例任务ID列表，审核动作落在流程实例任务（t_flow_instance_task）层级
     */
    @NotEmpty(message = "实例任务ID列表不能为空")
    @Schema(description = "实例任务ID列表", example = "[87,88]", requiredMode = Schema.RequiredMode.REQUIRED)
    private List<Long> instanceTaskIdList;

    /**
     * 审核结果：3通过 4驳回
     */
    @NotNull(message = "审核结果不能为空")
    @Schema(description = "审批状态（3 通过，4 驳回）", example = "3", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer auditStatus;

    /**
     * 审核备注，驳回时建议必填
     */
    @Schema(description = "审核备注", example = "同意", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String auditRemark;
}
