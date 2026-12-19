package com.zeroone.star.j8.transitcost.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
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
 * 维修表
 * </p>
 *
 * @author Violet Evergarden
 * @since 2026-11-25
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
    @TableId("repair_id")
    private Long repairId;

    /**
     * 模块ID
     */
    private Long moduleId;

    /**
     * 企业ID
     */
    private Long enterpriseId;

    /**
     * 模块类型
     */
    private Integer moduleType;

    /**
     * 维修人
     */
    private String repairPerson;

    /**
     * 维修厂家
     */
    private Long repairPlantId;

    /**
     * 维修附件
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
     * 删除状态
     */
    private Boolean deletedFlag;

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
