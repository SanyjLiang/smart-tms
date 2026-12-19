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
 * 货主跟进记录。
 */
@Getter
@Setter
@ToString
@TableName("t_shipper_track")
public class TraceReview_sgzj implements Serializable {
    private static final long serialVersionUID = 1L;

    @TableId(value = "track_id", type = IdType.ASSIGN_ID)
    private Long trackId;

    private Long employeeId;

    private Long shipperId;

    private Integer trackWay;

    private String intervieweeName;

    private LocalDateTime trackTime;

    private String trackContent;

    private LocalDateTime nextTrackTime;

    private String remark;

    private String attachment;

    private String ip;

    private LocalDateTime createTime;

    private LocalDateTime updateTime;
}
