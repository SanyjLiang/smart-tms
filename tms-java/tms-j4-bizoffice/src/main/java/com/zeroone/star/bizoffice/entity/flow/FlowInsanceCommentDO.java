package com.zeroone.star.bizoffice.entity.flow;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import java.io.Serial;
import java.io.Serializable;
import java.time.LocalDateTime;
import lombok.Data;

/**
 * 审批流评论。
 * 表名为 t_flow_insance_comment，其中的 insance 为库表固有拼写。
 *
 * @author wk
 */
@Data
@TableName("t_flow_insance_comment")
public class FlowInsanceCommentDO implements Serializable {

    @Serial
    private static final long serialVersionUID = 1L;

    /**
     * 主键
     */
    @TableId(value = "comment_id", type = IdType.ASSIGN_ID)
    private Long commentId;

    /**
     * 实例ID
     */
    private Long instanceId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 实例任务ID
     */
    private Long instanceTaskId;

    /**
     * 评论人
     */
    private Long creator;

    /**
     * 接收人
     */
    private String receiver;

    /**
     * 评论内容
     */
    private String content;

    /**
     * 删除状态
     */
    @TableLogic
    private Boolean deletedFlag;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;
}
