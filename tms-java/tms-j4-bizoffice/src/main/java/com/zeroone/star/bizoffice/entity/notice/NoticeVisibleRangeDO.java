package com.zeroone.star.bizoffice.entity.notice;

import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serial;
import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：通知公告可见范围实体（对应表 t_notice_visible_range）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
@Data
@TableName("t_notice_visible_range")
public class NoticeVisibleRangeDO implements Serializable {
    @Serial
    private static final long serialVersionUID = 1L;

    //这个表是没有主键的，不知道为啥这样设计

    /**
     * 通知/公告ID
     */
    private Long noticeId;

    /**
     * 数据类型：1员工 2部门，只有两种取值
     */
    private Integer dataType;
    /**
     * 员工或部门ID
     */
    private Integer dataId;
    /**
     * 创建时间
     */
    private LocalDateTime createTime;
}
