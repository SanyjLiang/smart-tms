package com.zeroone.star.bizoffice.entity.enterprise.flowconfig;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.io.Serial;
import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：流程节点实体，对应表 t_flow_task
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
@Getter
@Setter
@TableName("t_flow_task")
public class FlowTaskDO implements Serializable {

    @Serial
    private static final long serialVersionUID = 1L;

    /**
     * 任务ID
     */
    @TableId(value = "task_id", type = IdType.ASSIGN_ID)
    private Long taskId;

    /**
     * 流程ID
     */
    private Long flowId;

    /**
     * 企业ID
     */
    private Long enterpriseId;

    /**
     * 任务名称
     */
    private String taskName;

    /**
     * 任务类型：1开始，2审核，3网关，4抄送
     */
    private Integer taskType;

    /**
     * 任务配置信息（JSON格式存储）
     */
    private String taskConfig;

    /**
     * 任务监听
     */
    private String taskListener;

    /**
     * 操作代码，可根据此字段判断进行什么样的操作
     */
    private String operateCode;

    /**
     * 上级任务ID
     */
    private String parentIds;

    /**
     * 任务描述
     */
    private String taskDesc;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

}
