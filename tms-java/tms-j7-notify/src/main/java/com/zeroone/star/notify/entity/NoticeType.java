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
 * 描述：通知类型表 DO，对应数据表 t_notice_type
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_notice_type")
public class NoticeType implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 通知类型
     */
    @TableId(value = "notice_type_id", type = IdType.INPUT)
    private Long noticeTypeId;

    /**
     * 类型名称
     */
    private String noticeTypeName;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;
}
