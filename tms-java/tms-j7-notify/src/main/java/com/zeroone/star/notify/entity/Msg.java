package com.zeroone.star.notify.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：通知消息表 DO，对应数据表 t_msg
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_msg")
public class Msg implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 消息id
     */
    @TableId(value = "msg_id", type = IdType.INPUT)
    private Long msgId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 消息类型 100审批 200货主 300司机 400挂车 500车辆 600订单 700合同 800应收账款
     */
    private Integer msgType;

    /**
     * 消息子类型 消息主类型x10之后顺延，例如：审批开始是 1000 货主2000 司机 3000 等
     */
    private Integer msgSubType;

    /**
     * 接收者类型 1后管 2货主 3司机
     */
    private Integer receiverType;

    /**
     * 接收者id
     */
    private Long receiverId;

    /**
     * 相关数据id
     */
    private String dataId;

    /**
     * 标题
     */
    private String title;

    /**
     * 内容
     */
    private String content;

    /**
     * 是否已读
     */
    private Boolean readFlag;

    /**
     * 已读时间
     */
    private LocalDateTime readTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;
}
