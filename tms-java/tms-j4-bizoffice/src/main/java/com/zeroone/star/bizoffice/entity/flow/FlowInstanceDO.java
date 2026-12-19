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
 * 描述：流程实例表信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
@TableName(value ="t_flow_instance")
@Data
public class FlowInstanceDO implements Serializable {
    /**
     * 主键id
     */
    @TableId(type = IdType.ASSIGN_ID)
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
     * 流程类型
     */
    private Integer flowType;

    /**
     * 审批状态：1待审核 2审核中 3通过 4驳回 5抄送 9撤销
     */
    private Integer auditStatus;

    /**
     * 发起人id
     */
    private Long initiatorId;

    /**
     * 当前任务id
     */
    private Long currentTaskId;

    /**
     * 当前任务名称
     */
    private String currentTaskName;

    /**
     * 当前任务处理人id
     */
    private String currentHandlers;

    /**
     * 当前任务处理人名称
     */
    private String currentHandlerNames;

    /**
     * 当前任务的操作代码
     */
    private String currentOperateCode;

    /**
     * 业务id
     */
    private Long businessId;

    /**
     * 业务编号
     */
    private String businessCode;

    /**
     * 业务数据
     */
    private String businessData;

    /**
     * 业务扩展字段1
     */
    private String extendField1;

    /**
     * 业务扩展字段1字段名
     */
    private String extendFieldName1;

    /**
     * 业务扩展字段2
     */
    private String extendField2;

    /**
     * 业务扩展字段2字段名
     */
    private String extendFieldName2;

    /**
     * 业务扩展字段3
     */
    private String extendField3;

    /**
     * 业务扩展字段3字段名
     */
    private String extendFieldName3;

    /**
     * 业务扩展字段4
     */
    private String extendField4;

    /**
     * 业务扩展字段4字段名
     */
    private String extendFieldName4;

    /**
     * 业务扩展字段5
     */
    private String extendField5;

    /**
     * 业务扩展字段5字段名
     */
    private String extendFieldName5;

    /**
     * 业务扩展字段6
     */
    private String extendField6;

    /**
     * 业务扩展字段6字段名
     */
    private String extendFieldName6;

    /**
     * 业务扩展字段7
     */
    private String extendField7;

    /**
     * 业务扩展字段7字段名
     */
    private String extendFieldName7;

    /**
     * 业务扩展字段8
     */
    private String extendField8;

    /**
     * 业务扩展字段8字段名
     */
    private String extendFieldName8;

    /**
     * 业务扩展字段9
     */
    private String extendField9;

    /**
     * 业务扩展字段9字段名
     */
    private String extendFieldName9;

    /**
     * 业务扩展字段10
     */
    private String extendField10;

    /**
     * 业务扩展字段10字段名
     */
    private String extendFieldName10;

    /**
     * 申请备注
     */
    private String remark;

    /**
     * 流程结束时间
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
        FlowInstanceDO other = (FlowInstanceDO) that;
        return other.getInstanceId() != null && getInstanceId() != null
            && this.getInstanceId().equals(other.getInstanceId());
    }

    @Override
    public int hashCode() {
        return this.getInstanceId() == null ? 0 : this.getInstanceId().hashCode();
    }

}