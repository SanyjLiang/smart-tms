package com.zeroone.star.j8.transitcost.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.TableField;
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
 * 自有车-油卡收入
 * </p>
 *
 * @author changmeng
 * @since 2026-11-24
 */
@Getter
@Setter
@ToString
@TableName("t_car_cost_oil_card_receive")
public class CarCostOilCardReceive implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 油卡收入ID
     */
    @TableId("oil_card_receive_id")
    private Long oilCardReceiveId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 运单ID
     */
    private Long waybillId;

    /**
     * 司机ID
     */
    private Long driverId;

    /**
     * 车辆ID
     */
    private Long vehicleId;

    /**
     * 油卡ID
     */
    private Long oilCardId;

    /**
     * 收入金额
     */
    private BigDecimal amount;

    /**
     * 附件
     */
    private String attachment;

    /**
     * 备注
     */
    private String remark;

    /**
     * 审核状态
     */
    private Byte auditStatus;

    /**
     * 审核备注
     */
    private String auditRemark;

    /**
     * 创建人
     */
    private Long createUserId;

    /**
     * 创建人名字
     */
    private String createUserName;

    /**
     * 创建人类型
     */
    private Byte createUserType;

    /**
     * 创建人类型描述
     */
    private String createUserTypeDesc;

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
