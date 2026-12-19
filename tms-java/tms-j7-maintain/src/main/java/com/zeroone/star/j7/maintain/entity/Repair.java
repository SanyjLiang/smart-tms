package com.zeroone.star.j7.maintain.entity;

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
 * 描述：车辆维修表 DO，对应数据表 t_repair
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_repair")
public class Repair implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 维修ID
     */
    @TableId(value = "repair_id", type = IdType.ASSIGN_ID)
    private Long repairId;

    /**
     * 维修对象ID（车辆ID或托架ID）
     */
    private Long moduleId;

    /**
     * 企业ID
     */
    private Long enterpriseId;

    /**
     * 维修类型 1车辆 2挂车
     */
    private Integer moduleType;

    /**
     * 维修人
     */
    private String repairPerson;

    /**
     * 维修厂家ID
     */
    private Long repairPlantId;

    /**
     * 维修配件附件（图片URL）
     */
    private String attachment;

    /**
     * 备注
     */
    private String remark;

    /**
     * 维修时间
     */
    private LocalDateTime repairDate;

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
