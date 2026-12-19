package com.zeroone.star.bizoffice.entity.flow;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import java.io.Serializable;
import java.time.LocalDateTime;
import java.util.concurrent.Flow;

import lombok.Data;

/**
 * <p>
 * 描述：流程实例任务表信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
@TableName(value ="t_flow_instance_task")
@Data
public class FlowInstanceTaskDO implements Serializable {
    /**
     * 主键ID
     */
    @TableId(type = IdType.ASSIGN_ID)
    private Long instanceTaskId;

    /**
     * 流程实例d
     */
    private Long instanceId;

    /**
     * 流程id
     */
    private Long flowId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 任务id
     */
    private Long taskId;

    /**
     * 任务类型：1开始，2审核，3网关，4抄送
     */
    private Integer taskType;

    /**
     * 任务名称
     */
    private String taskName;

    /**
     * 任务监听
     */
    private String taskListener;

    /**
     * 操作代码
     */
    private String operateCode;

    /**
     * 任务处理人id
     */
    private String handlers;

    /**
     * 任务处理人名称
     */
    private String handlerNames;

    /**
     * 是否此任务已处理
     */
    private Integer handleFlag;

    /**
     * 审核状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销
     */
    private Integer auditStatus;

    /**
     * 审核备注
     */
    private String auditRemark;

    /**
     * 审批时间
     */
    private LocalDateTime finishTime;

    /**
     * 创建时间
     */
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    @TableField(exist = false)
    private static final long serialVersionUID = 1L;

    @Override
    public boolean equals(Object that) {
        FlowInstanceTaskDO other = (FlowInstanceTaskDO) that;
        return other.getInstanceId() != null && getInstanceId() != null
                && this.getInstanceId().equals(other.getInstanceId());
    }

    @Override
    public int hashCode() {
        return this.getInstanceId() == null ? 0 : this.getInstanceId().hashCode();
    }

}