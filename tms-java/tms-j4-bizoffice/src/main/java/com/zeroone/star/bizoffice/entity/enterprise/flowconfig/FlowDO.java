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
 * 描述：流程配置实体，对应表 t_flow
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author  william
 * @version 1.0.0
 */
@Getter
@Setter
@TableName("t_flow")
public class FlowDO implements Serializable {

    @Serial
    private static final long serialVersionUID = 1L;

    /**
     * 流程ID
     */
    @TableId(value = "flow_id", type = IdType.ASSIGN_ID)
    private Long flowId;

    /**
     * 流程类型
     */
    private Integer flowType;

    /**
     * 流程名称
     */
    private String flowName;

    /**
     * 流程配置（JSON格式存储）
     */
    private String flowConfig;

    /**
     * 流程描述
     */
    private String flowDesc;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

}
