package com.zeroone.star.oilcard.entity;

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
 * ETC表
 * </p>
 *
 * @author hahaha
 * @since 2026-11-21
 */
@Getter
@Setter
@ToString
@TableName("t_etc")
public class TEtc implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * ID
     */
    @TableId("etc_id")
    private Long etcId;

    /**
     * 油卡号
     */
    private String etcNo;

    /**
     * 所属公司
     */
    private Long enterpriseId;

    /**
     * 类型
     */
    private String type;

    /**
     * 持卡人
     */
    private Long userId;

    /**
     * 持卡人姓名
     */
    private String userName;

    /**
     * 持卡车
     */
    private Long useVehicleId;

    /**
     * 持卡时间
     */
    private LocalDateTime useTime;

    /**
     * 密码
     */
    private String password;

    /**
     * 备注
     */
    private String remark;

    /**
     * 禁用状态
     */
    private Boolean disabledFlag;

    /**
     * 删除状态
     */
    private Boolean deletedFlag;

    /**
     * 创建人ID
     */
    private Long createUserId;

    /**
     * 更新人ID
     */
    private Long updateUserId;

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
