package com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;

/**
 * <p>
 * 描述：审批节点配置VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
@Data
@Schema(description = "审批节点配置VO")
public class TaskConfigVO {

    @Schema(description = "审批人类型：0所有人 1指定人员 2指定角色 3指定部门 4发起人部门主管 5发起人自己 6自定义服务",
            requiredMode = Schema.RequiredMode.REQUIRED, example = "2")
    private Integer handlerType;

    @Schema(description = "审批配置ID集合，指定人员/角色/部门类型时返回",
            requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "[13]")
    private List<Long> configIdList;

    @Schema(description = "自定义服务Bean名称，自定义服务类型时返回",
            requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "oilCardRechargeCheckTask")
    private String serviceName;
}
