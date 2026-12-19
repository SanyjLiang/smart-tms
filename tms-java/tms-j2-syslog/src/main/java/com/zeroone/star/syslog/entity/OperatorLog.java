package com.zeroone.star.syslog.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：操作日志实体对象（对应表 t_operate_log）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author ZhangZikun6666
 * @version 1.0.0
 */
@Data
@TableName("t_operate_log")
public class OperatorLog implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键
     */
    @TableId(value = "operate_log_id", type = IdType.ASSIGN_ID)
    private Long operateLogId;

    /**
     * 用户id
     */
    private Long operateUserId;

    /**
     * 用户名称
     */
    private String operateUserName;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 操作模块
     */
    private String module;

    /**
     * 操作内容
     */
    private String content;

    /**
     * 请求路径
     */
    private String url;

    /**
     * 请求方法
     */
    private String method;

    /**
     * 请求参数
     */
    private String param;

    /**
     * 请求结果 0失败 1成功
     */
    private Integer successFlag;

    /**
     * 失败原因
     */
    private String failReason;

    /**
     * ip地址
     */
    private String ip;

    /**
     * userAgent
     */
    private String userAgent;

    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
