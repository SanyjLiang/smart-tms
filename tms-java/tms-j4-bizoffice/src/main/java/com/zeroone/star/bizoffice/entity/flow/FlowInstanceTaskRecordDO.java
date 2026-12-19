package com.zeroone.star.bizoffice.entity.flow;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import java.io.Serializable;
import java.time.LocalDateTime;
import lombok.Data;


/**
 * <p>
 * 描述：流程实例任务记录表信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
@TableName(value ="t_flow_instance_task_record")
@Data
public class FlowInstanceTaskRecordDO implements Serializable {
    /**
     * 主键ID
     */
    @TableId(type = IdType.ASSIGN_ID)
    private Long recordId;

    /**
     * 流程实例id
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
     * 处理人id
     */
    private Long handler;

    /**
     * 审核状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销
     */
    private Integer auditStatus;

    /**
     * 审核评论
     */
    private String auditRemark;

    /**
     * 更新时间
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
        FlowInstanceTaskRecordDO other = (FlowInstanceTaskRecordDO) that;
        return other.getInstanceId() != null && getInstanceId() != null
                && this.getInstanceId().equals(other.getInstanceId());
    }

    @Override
    public int hashCode() {
        return this.getInstanceId() == null ? 0 : this.getInstanceId().hashCode();
    }
}