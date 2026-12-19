package com.zeroone.star.tmsShipper.entity.mzj;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：货主跟进记录 t_shipper_track
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_shipper_track")
public class TShipperTrack implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键ID
     */
    @TableId(value = "track_id", type = IdType.ASSIGN_ID)
    private Long trackId;

    /**
     * 员工id(跟进人)
     */
    private Long employeeId;

    /**
     * 货主ID
     */
    private Long shipperId;

    /**
     * 跟进方式: 1微信 2电话 3面谈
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
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
