package com.zeroone.star.tmsShipper.entity;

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
 * 货主跟进记录
 * </p>
 */
@Getter
@Setter
@ToString
@TableName("t_shipper_track")
public class Shipper implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键ID
     */
    @TableId(value = "track_id", type = IdType.ASSIGN_ID)
    private Long trackId;

    /**
     * 员工id
     */
    private Long employeeId;

    /**
     * 货主ID
     */
    private Long shipperId;

    /**
     * 跟进方式
     */
    private Integer trackWay;

    /**
     * 被拜访人名称
     */
    private String intervieweeName;

    /**
     * 跟进时间
     */
    private LocalDateTime trackTime;

    /**
     * 跟进内容
     */
    private String trackContent;

    /**
     * 下次跟进时间
     */
    private LocalDateTime nextTrackTime;

    /**
     * 备注
     */
    private String remark;

    /**
     * 附件
     */
    private String attachment;

    /**
     * ip
     */
    private String ip;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;
}
