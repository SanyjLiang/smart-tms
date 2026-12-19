package com.zeroone.star.j7.maintain.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：车辆审车表 DO，对应数据表 t_review
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_review")
public class Review implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 审车表ID
     */
    @TableId(value = "review_id", type = IdType.AUTO)
    private Long reviewId;

    /**
     * 车辆ID
     */
    private Long vehicleId;

    /**
     * 企业ID
     */
    private Long enterpriseId;

    /**
     * 审车人
     */
    private String reviewPerson;

    /**
     * 审车费用
     */
    private BigDecimal reviewAmount;

    /**
     * 审车地点
     */
    private String reviewPlant;

    /**
     * 备注
     */
    private String remark;

    /**
     * 审车时间
     */
    private LocalDateTime reviewDate;

    /**
     * 删除状态 0未删除 1已删除
     */
    private Integer deletedFlag;

    /**
     * 创建人ID
     */
    private Long createUserId;

    /**
     * 创建人
     */
    private String createUserName;

    /**
     * 更新人ID
     */
    private Long updateUserId;

    /**
     * 更新人
     */
    private String updateUserName;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;
}
