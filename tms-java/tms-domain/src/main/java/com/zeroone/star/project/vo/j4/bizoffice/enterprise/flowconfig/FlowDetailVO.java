package com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 描述：流程配置详情VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
@Data
@Schema(description = "流程配置详情VO")
public class FlowDetailVO {

    @Schema(description = "流程主键ID", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "10001")
    private Long flowId;

    @Schema(description = "流程类型", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "1")
    private Integer flowType;

    @Schema(description = "流程名称", requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "审批提醒流程")
    private String flowName;

    /**
     * 点击"编辑"之后弹出的列表
     */
    @Schema(description = "流程节点列表",requiredMode = Schema.RequiredMode.NOT_REQUIRED, example = "[]")
    private List<FlowTaskVO> taskList;


    /**
     * 创建时间修改时间可以考虑保留 （前端查看日志）
     */
    @Schema(description = "创建时间", requiredMode = Schema.RequiredMode.REQUIRED, example = "2026-11-20 10:00:00")
    private LocalDateTime createTime;

    @Schema(description = "更新时间", requiredMode = Schema.RequiredMode.REQUIRED, example = "2026-11-20 15:30:00")
    private LocalDateTime updateTime;
}
