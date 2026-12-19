package com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

import java.util.List;

/**
 * <p>
 * 描述：任务审批人配置DTO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
@Data
@Schema(description = "任务审批人配置信息，包含审批人类型、审批人id集合等")
public class TaskConfigDTO {

    @NotNull(message = "审批人类型不能为空")
    @Schema(description = "审批人类型：0所有人 1指定人员 2指定角色 3指定部门 4发起人部门主管 5发起人自己 6自定义服务",
            requiredMode = Schema.RequiredMode.REQUIRED, example = "2")
    private Integer handlerType;

    @Schema(description = "审批人ID集合，指定人员/角色/部门类型时必填，对应存储用户ID/角色ID/部门ID",
            requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "[13]")
    private List<Long> configIdList;

    @Schema(description = "自定义服务标识，【自定义服务】类型时必填",
            requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "oilCardRechargeCheckTask")
    private String serviceName;
}
